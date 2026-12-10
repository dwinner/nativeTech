use crate::playable::Playable;

pub struct VideoGame
{
   name: String,
   platform: String,
}

impl VideoGame
{
   pub fn new(name: String, platform: String) -> Self
   {
      Self { name, platform }
   }
}

impl Playable for VideoGame
{
   fn play(&self)
   {
      println!("Launching game: {} on platform {}", self.name, self.platform);
   }
}
