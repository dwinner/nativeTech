use clap::{Args, Parser, Subcommand};

#[derive(Parser, Debug)]
#[command(
   author = "dwinner@inbox.ru",
   version = "1.0",
   about = "Concurrent word counter",
   name = "Concurrent word counter"
)]
pub struct Cli {
   #[arg(short, long, action = clap::ArgAction::Count)]
   debug: u8,

   /// WC-commands
   #[command(subcommand)]
   pub command: Option<Commands>,
}

#[derive(Subcommand, Debug)]
pub enum Commands {
   /// Files command
   Files(FilesCommand),
}

#[derive(Debug, Args)]
pub struct FilesCommand {
   /// A list of files to process
   #[clap(short = 'f', long = "files", num_args = 1.., value_delimiter = ' ')]
   pub input: Option<Vec<String>>,
}
