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

/*
   TODO: For each file path, do the following:
-  Spawn a new thread dedicated to processing that file
-  The thread should do the following:
-  Read the content of the file (handle potential std::io::Errors).
-  Convert the content to lowercase.
-  Split the content into words (you can define what a “word” is: split_
   whitespace is a good start, but you might want to filter out punctuation).
-  Count the frequency of each word within that file,
   storing it in a local HashMap<String, u32>.
-  Send this local HashMap back to the main thread using an mpsc channel.

The main thread should do the following:
-  Create an mpsc channel before spawning threads. Sender clones will be
   moved into each thread.
-  Collect all the JoinHandles from the spawned threads.
-  Collect all the partial HashMaps sent back by the worker threads via the
   receiver end of the channel. (Remember to receive for each thread you
   spawned.)
-  Aggregate all the partial HashMaps into a single, final HashMap<String,
   u32> that contains the total word counts across all files.
-  Wait for all threads to complete using join().
-  Print the top N (e.g., 10) most frequent words and their counts from the
   final aggregated map.

Error handling:
   If a file cannot be read, the respective thread should send an error indication back
   to the main thread (e.g., wrap the HashMap in a Result<HashMap<_,_>, String> ),
   or the main thread can log an error if recv() fails for a particular thread’s expected
   result. For simplicity, you could have threads print an error message and send an
   empty HashMap if they fail to read their file.
*/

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
