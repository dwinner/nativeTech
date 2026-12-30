/**
 * Usage: concurrent_word_counter -- files -f "alice.txt" "great_gatsby.txt" "war_and_peace.txt"
 */
use crate::cli::{Cli, Commands};
use crate::wc_utils::get_file_stats;
use clap::Parser;
use std::process;

pub mod cli;
pub mod file_stats;
pub mod wc_utils;

const EXIT_FAILURE: i32 = 1;

fn main() -> anyhow::Result<()> {
   let args = Cli::parse();
   let mut input_files: Vec<String> = vec!["".to_string()];

   match args.command {
      Some(Commands::Files(command)) => {
         if let Some(input) = &command.input {
            input_files = input.to_vec();
         } else {
            eprintln!("Please provide one or more file names.");
            process::exit(EXIT_FAILURE);
         }

         for file in input_files {
            let file_stats = get_file_stats(&file)?;
            println!("\n--- Statistics for '{}' ---", file);
            println!("{}", file_stats);
         }
      }
      None => println!("Unknown command. Use '--help' for usage instructions."),
   };

   Ok(())
}
