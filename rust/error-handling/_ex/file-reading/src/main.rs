use std::io::ErrorKind;

fn main()
{
   let ok_file = "fox.txt";
   let err_file = "abra.txt";

   read_file(ok_file);
   read_file(err_file);
}

fn read_file(file_path: &str)
{
   let ok_content = read_content(file_path);
   match ok_content
   {
      Ok(content) =>
      {
         println!("File content: {}", content);
      }
      Err(err) =>
      {
         match err.kind()
         {
            ErrorKind::NotFound =>
            {
               println!("File '{}' isn't found", file_path);
            }
            ErrorKind::PermissionDenied =>
            {
               println!("Permission denied");
            }
            // etc.
            _ =>
            {
               println!("Some strange things happened");
            }
         }
      }
   }
}

fn read_content(path: &str) -> Result<String, std::io::Error>
{
   std::fs::read_to_string(path)
}
