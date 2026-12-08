use crate::audio_book::AudioBook;
use crate::metadata::Metadata;
use crate::playable::Playable;
use crate::video_game::VideoGame;

pub mod audio_book;
pub mod metadata;
pub mod playable;
pub mod video_game;

fn main()
{
   let book = AudioBook::new("Harry Potter".to_string(), "J. Rolling".to_string());
   let game = VideoGame::new("Doom".to_string(), "Dos".to_string());
   consume_media(&book);
   consume_media(&game);

   let metadata;
   {
      let desc: String = String::from("Some metadata");
      metadata = Metadata { description: &desc };
      println!("Desc: {}", metadata.description);
   }
}

fn consume_media<T>(media: &T)
where
   T: Playable,
{
   media.play();
}
