use std::collections::HashMap;
use std::io::{BufRead, BufReader, Write};
use std::net::{TcpListener, TcpStream};

fn main() -> std::io::Result<()> {
   let mut values: HashMap<String, String> = HashMap::new();
   let server = "127.0.0.1";
   let port = "8989";
   let server_endpoint = format!("{}:{}", server, port);
   let listener = TcpListener::bind(&server_endpoint)?;
   println!("Key-Value server started listening on {}", server_endpoint);

   for stream_res in listener.incoming() {
      match stream_res {
         Ok(stream) => {
            if let Err(err) = handle_client(stream, &mut values) {
               eprintln!("Error handling client: {}", err);
            }
         }
         Err(err) => {
            eprintln!("Failed to accept incoming connection: {}", err);
         }
      }
   }

   Ok(())
}

fn handle_client(mut stream: TcpStream, values: &mut HashMap<String, String>) -> std::io::Result<()> {
   let client_addr = stream.peer_addr().unwrap_or_else(|_| "unknown".parse().unwrap());
   println!("Handling connection from {}", client_addr);

   let mut reader = BufReader::new(&stream);
   let mut request_line = String::new();
   if reader.read_line(&mut request_line).is_err() {
      eprintln!("Failed to read request line from {}", client_addr);
      return Ok(());
   }

   let request = request_line.split_whitespace().collect::<Vec<&str>>();
   const SET_COMMAND: usize = 3;
   const GET_COMMAND: usize = 2;
   match request.len() {
      SET_COMMAND => {
         let command = request[0];
         let key = request[1];
         let value = request[2].to_owned();
         if command == "SET" {
            if let Some(val) = values.get_mut(key) {
               *val = value;
               let response = "OK\n".to_string();
               if let Err(err) = stream.write_all(response.as_bytes()) {
                  eprintln!("Error sending response to {}: {}", client_addr, err);
               } else {
                  return Ok(());
               }
            }
         }
      }
      GET_COMMAND => {
         let command = request[0];
         if command == "GET" {
            let key = request[1];
            let response = match values.get(key) {
               Some(val) => format!("VALUE: {}\n", val),
               None => "NOT_FOUND\n".to_string(),
            };

            if let Err(err) = stream.write_all(response.as_bytes()) {
               eprintln!("Error sending response to {}: {}", client_addr, err);
            } else {
               return Ok(());
            }
         }
      }
      _ => {
         let response = "INVALID_COMMAND\n";
         eprintln!("Invalid request");
         if let Err(err) = stream.write_all(response.as_bytes()) {
            eprintln!("Error sending response to {}: {}", client_addr, err);
         } else {
            return Ok(());
         }
      }
   }

   Ok(())
}
