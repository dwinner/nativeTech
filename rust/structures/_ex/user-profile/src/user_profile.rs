use std::fmt;
use std::fmt::Formatter;

// #[derive(Debug)]
pub(crate) struct UserProfile
{
   user_name: String,
   email: String,
   age: u32,
   phone_number: String,
   address: String,
   active: bool,
}

impl UserProfile
{
   pub(crate) fn new(
      a_username: String,
      an_email: String,
      an_age: u32,
      a_phone_number: String,
      an_address: String,
   ) -> Self
   {
      Self {
         user_name: a_username,
         email: an_email,
         age: an_age,
         phone_number: a_phone_number,
         address: an_address,
         active: true,
      }
   }

   pub(crate) fn set_phone_number(&mut self, a_phone_number: &str)
   {
      self.phone_number = a_phone_number.to_string();
   }

   pub(crate) fn set_address(&mut self, an_address: &str)
   {
      self.address = an_address.to_string();
   }

   pub(crate) fn deactivate(&mut self)
   {
      self.active = false;
   }

   pub(crate) fn reactivate(&mut self)
   {
      self.active = true;
   }

   pub(crate) fn set_email(&mut self, email: &str)
   {
      self.email = email.to_owned();
   }

   pub(crate) fn set_age(&mut self, age: u32)
   {
      self.age = age;
   }
}

impl fmt::Debug for UserProfile
{
   fn fmt(&self, f: &mut Formatter<'_>) -> fmt::Result
   {
      write!(f, "User name: {}. Age: {}", self.user_name, self.age)
   }
}
