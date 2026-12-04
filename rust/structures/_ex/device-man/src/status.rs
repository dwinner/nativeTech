#[derive(Debug)]
pub enum Status
{
   Online,
   Offline,
   Connecting
   {
      attempts: u32,
   },
   Maintenance,
}

impl Status
{
   pub fn current_state(&self) -> String
   {
      match self
      {
         Status::Online => "It's online".to_string(),
         Status::Offline => "It's offline".to_string(),
         Status::Connecting { attempts } => format!("Has {} attempts", attempts),
         Status::Maintenance => "In Maintenance".to_string(),
      }
   }
}
