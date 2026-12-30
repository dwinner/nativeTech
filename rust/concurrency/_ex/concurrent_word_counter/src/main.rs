use crate::file_stats::FileStats;
use std::fs::File;
use std::io::{BufRead, BufReader};
use std::path::Path;
use std::{env, fs, io, process};

pub mod file_stats;

const EXIT_FAILURE: i32 = 1;

fn main() -> io::Result<()> {
   // Get file path from command-line arguments
   let file_path_str = match env::args().nth(1) {
      Some(path) => path,
      None => {
         eprintln!("Usage: concurrent_word_counter <file_path>");
         process::exit(EXIT_FAILURE);
      }
   };

   let file_path = Path::new(&file_path_str);

   // Open the file and prepare to read it line by line
   let file = File::open(file_path)?;
   let reader = BufReader::new(file);

   // Process the file to gather stats
   let mut stats = FileStats::default();

   for line in reader.lines() {
      let line = line?;
      stats.lines_count += 1;
      stats.words_count += line.split_whitespace().count();
      stats.chars_count += line.chars().count();
   }

   // Get the total file size in bytes from metadata for accuracy
   let file_size_bytes = fs::metadata(file_path)?.len();

   // Print results
   println!("\n--- Statistics for '{}' ---", file_path.display());
   println!(" Lines:      {}", stats.lines_count);
   println!(" Words:      {}", stats.words_count);
   println!(" Characters: {}", stats.chars_count);
   println!(" Bytes:      {}", file_size_bytes);

   Ok(())
}
