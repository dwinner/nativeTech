use crate::wc_utils::get_file_stats;
use std::{env, process};

pub mod file_stats;
pub mod wc_utils;

const EXIT_FAILURE: i32 = 1;

fn main() -> anyhow::Result<()> {
   // Get file path from command-line arguments
   let file_path_str = match env::args().nth(1) {
      Some(path) => path,
      None => {
         eprintln!("Usage: concurrent_word_counter <file_path>");
         process::exit(EXIT_FAILURE);
      }
   };

   let file_stats = get_file_stats(&file_path_str)?;

   // Print results
   println!("\n--- Statistics for '{}' ---", file_path_str);
   println!("{}", file_stats);

   Ok(())
}
