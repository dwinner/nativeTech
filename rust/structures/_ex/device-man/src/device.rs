use crate::status::Status;

#[derive(Debug)]
pub struct Device
{
   id: u32,
   name: String,
   status: Status,
   ip_address: String,
   location: String,
}

impl Device
{
   pub fn new(id: u32, name: String, ip_address: String, location: String) -> Self
   {
      Self {
         id,
         name,
         status: Status::Offline,
         ip_address,
         location,
      }
   }

   pub fn set_status(&mut self, new_status: Status)
   {
      self.status = new_status;
   }

   pub fn get_status_message(&self) -> String
   {
      match &self.status
      {
         Status::Online =>
         {
            format!("Device '{}' ({}) is online.", self.name, self.id)
         }
         Status::Offline =>
         {
            format!("Device '{}' ({}) is offline.", self.name, self.id)
         }
         Status::Connecting { attempts } =>
         {
            format!("Device '{}' is connecting (attempt {}).", self.name, attempts)
         }
         Status::Maintenance =>
         {
            format!("Device '{}' ({}) is under maintenance.", self.name, self.id)
         }
      }
   }

   pub fn set_ip_address(&mut self, ip_address: String)
   {
      self.ip_address = ip_address;
   }

   pub fn set_location(&mut self, location: String)
   {
      self.location = location;
   }

   pub fn status(&self) -> &Status
   {
      &self.status
   }
}
