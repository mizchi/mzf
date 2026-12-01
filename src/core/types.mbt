///|
/// Item represents a single candidate line from stdin
#derive(Show, Eq)
pub struct Item {
  text : String
  original_index : Int32
}

///|
/// MatchResult represents a matched item with score and match positions
#derive(Show, Eq)
pub struct MatchResult {
  item : Item
  score : Int32
  match_positions : Array[Int32]
}

///|
pub fn Item::new(text : String, original_index : Int32) -> Item {
  { text, original_index, }
}

///|
pub fn MatchResult::new(
  item : Item,
  score : Int32,
  match_positions : Array[Int32],
) -> MatchResult {
  { item, score, match_positions, }
}
