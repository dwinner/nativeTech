use crate::playable::Playable;

pub struct AudioBook
{
   title: String,
   author: String,
}

impl AudioBook
{
   pub fn new(title: String, author: String) -> Self
   {
      Self { title, author }
   }
}

impl Playable for AudioBook
{
   fn play(&self)
   {
      println!("Now playing book: {}. (Author - {})", self.title, self.author);
   }
}
