use std::fmt;
use std::fmt::Formatter;

#[derive(Debug, Default)]
pub struct FileStats {
   pub lines_count: usize,
   pub words_count: usize,
   pub chars_count: usize,
   pub bytes_count: u64,
}

impl fmt::Display for FileStats {
   fn fmt(&self, f: &mut Formatter<'_>) -> fmt::Result {
      writeln!(f, " Lines:      {}", self.lines_count)?;
      writeln!(f, " Words:      {}", self.words_count)?;
      writeln!(f, " Characters: {}", self.chars_count)?;
      writeln!(f, " Bytes:      {}", self.bytes_count)
   }
}
