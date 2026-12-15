use crate::voice::Voice;

pub(crate) struct Dog {}

impl Voice for Dog
{
   fn speak(&self)
   {
      println!("Woof!");
   }
}
