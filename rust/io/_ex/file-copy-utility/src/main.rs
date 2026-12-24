/**
 * run --package file-copy-utility --bin file-copy-utility -- "input.txt" "output.txt"
 */
use std::path::Path;
use std::{env, fs, process};

const ARG_COUNT: usize = 3;
const ERR_EXIT_CODE: i32 = 1;

fn main() -> Result<(), Box<dyn std::error::Error>> {
   // Get src_file and dst_file
   let args = env::args().collect::<Vec<String>>();
   match args.len() {
      ARG_COUNT => {
         let src_file = &args[1];
         let dst_file = &args[2];

         // Read entire content of a source file
         let src_path = Path::new(src_file);
         let read_res = fs::read_to_string(src_path);
         match read_res {
            Ok(src_content) => {
               let dst_path = Path::new(dst_file);

               // Write it to the output file
               if let Err(write_err) = fs::write(dst_path, src_content) {
                  eprintln!("Error while writing: {}", write_err);
                  process::exit(ERR_EXIT_CODE);
               }

               // Check the size for accuracy
               let src_file_len = fs::metadata(src_path)?.len();
               let dst_file_len = fs::metadata(dst_path)?.len();
               assert_eq!(src_file_len, dst_file_len, "Something went wrong while copying");

               Ok(())
            }
            Err(err) => {
               eprintln!("Unexpected while reading: {}", err);
               process::exit(ERR_EXIT_CODE);
            }
         }
      }
      _ => {
         eprintln!("Usage: file-copy-utility `input-file` `output-file`");
         process::exit(ERR_EXIT_CODE);
      }
   }
}
