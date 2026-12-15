use crate::voice::Voice;

pub(crate) struct Cat {}

impl Voice for Cat
{
   fn speak(&self)
   {
      println!("Meow!");
   }
}
