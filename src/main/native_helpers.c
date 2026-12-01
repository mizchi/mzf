/* Native helpers specific to mzf. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void tui_print_stdout(const char* str, int len) {
    write(STDOUT_FILENO, str, len);
    fflush(stdout);
}

int tui_stdin_is_tty(void) {
    return isatty(STDIN_FILENO) ? 1 : 0;
}

char* tui_read_file(const char* path, int path_len, int* out_len) {
    *out_len = 0;

    // Null-terminate the path
    char* path_str = malloc(path_len + 1);
    if (!path_str) return NULL;
    memcpy(path_str, path, path_len);
    path_str[path_len] = '\0';

    FILE* f = fopen(path_str, "r");
    free(path_str);
    if (!f) return NULL;

    // Get file size
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);

    if (size <= 0) {
        fclose(f);
        return NULL;
    }

    char* buf = malloc(size + 1);
    if (!buf) {
        fclose(f);
        return NULL;
    }

    size_t read_size = fread(buf, 1, size, f);
    fclose(f);

    buf[read_size] = '\0';
    *out_len = (int)read_size;
    return buf;
}

int tui_write_file(const char* path, int path_len, const char* content, int content_len) {
    char* path_str = malloc(path_len + 1);
    if (!path_str) return -1;
    memcpy(path_str, path, path_len);
    path_str[path_len] = '\0';

    FILE* f = fopen(path_str, "w");
    free(path_str);
    if (!f) return -1;

    fwrite(content, 1, content_len, f);
    fclose(f);
    return 0;
}

int tui_exec_command(const char* cmd, int cmd_len, char* out_buf, int out_buf_len) {
    // Null-terminate the command and append stderr redirect
    // Format: "cmd 2>&1" to capture both stdout and stderr
    char* cmd_str = malloc(cmd_len + 6); // +6 for " 2>&1\0"
    if (!cmd_str) return -1;
    memcpy(cmd_str, cmd, cmd_len);
    memcpy(cmd_str + cmd_len, " 2>&1", 6); // includes null terminator

    FILE* fp = popen(cmd_str, "r");
    free(cmd_str);
    if (!fp) return -1;

    // Read output directly into provided buffer
    size_t total_len = 0;
    size_t remaining = out_buf_len - 1; // Leave room for null terminator

    while (remaining > 0) {
        size_t n = fread(out_buf + total_len, 1, remaining, fp);
        if (n == 0) break;
        total_len += n;
        remaining -= n;
    }

    pclose(fp);
    out_buf[total_len] = '\0';
    return (int)total_len;
}
