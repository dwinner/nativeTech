/**
 * Usage: concurrent_word_counter -- files -f "alice.txt" "great_gatsby.txt" "war_and_peace.txt"
 */
use crate::cli::{Cli, Commands};
use clap::Parser;
use std::collections::HashMap;
use std::path::Path;
use std::sync::mpsc;
use std::{fs, process, thread};

pub mod cli;
pub mod file_stats;
pub mod wc_utils;

/*
The main thread should do the following:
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

         let (tx_main, rx_main) = mpsc::channel();
         let mut handles = vec![];
         for file in input_files {
            let tx_local = tx_main.clone();
            let handle = thread::spawn(move || {
               let path = Path::new(&file);
               let content_res = fs::read_to_string(path);
               let wc_hash_map = match content_res {
                  Ok(content) => {
                     let content = content.to_lowercase();
                     let mut word_stat: HashMap<String, u32> = HashMap::new();
                     for word in content.split_whitespace() {
                        let word_count = word_stat.entry(word.to_string()).or_insert(u32::default());
                        *word_count += 1;
                     }

                     word_stat
                  }
                  Err(err) => {
                     eprintln!("Error reading file {}", err);
                     HashMap::new()
                  }
               };

               tx_local.send(wc_hash_map).expect("failed to send");
            });
            handles.push(handle);
         }

         let mut total_stat: HashMap<String, u32> = HashMap::new();
         for wc_stat in rx_main {
            for (word, count) in wc_stat {
               total_stat
                  .entry(word)
                  .and_modify(|total_count| *total_count += count)
                  .or_insert(count);
            }
         }

         for handle in handles {
            handle.join().unwrap();
         }
      }
      None => println!("Unknown command. Use '--help' for usage instructions."),
   };

   Ok(())
}
