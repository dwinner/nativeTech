use crate::file_stats::FileStats;
use anyhow::Result;
use std::fs;
use std::fs::File;
use std::io::{BufRead, BufReader};
use std::path::Path;

pub fn get_file_stats(file_path: &str) -> Result<FileStats> {
   let file_path = Path::new(file_path);

   // Open the file and prepare to read it line by line
   let file = File::open(file_path)?;
   let reader = BufReader::new(file);

   // Process the file to gather stats
   let mut file_stats = FileStats::default();

   for line in reader.lines() {
      let line = line?;
      file_stats.lines_count += 1;
      file_stats.words_count += line.split_whitespace().count();
      file_stats.chars_count += line.chars().count();
   }

   // Get the total file size in bytes from metadata for accuracy
   file_stats.bytes_count += fs::metadata(file_path)?.len();

   Ok(file_stats)
}
