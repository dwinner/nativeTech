use crate::document::Document;
use crate::text_viewer::TextViewer;
use crate::word_counter::WordCounter;
use std::rc::Rc;

pub mod document;
pub mod text_viewer;
pub mod word_counter;

fn main()
{
   let document = Document {
      content: "Some shared content".to_string(),
   };

   let shared_document = Rc::new(document);
   println!("Strong reference count is {}", Rc::strong_count(&shared_document));

   let text_viewer = TextViewer {
      document: Rc::clone(&shared_document),
   };
   println!("Strong reference count is {}", Rc::strong_count(&shared_document));

   let word_counter = WordCounter {
      document: Rc::clone(&shared_document),
   };
   println!("Strong reference count is {}", Rc::strong_count(&shared_document));

   println!("Content: {}", text_viewer.document.content);
   println!("Content length: {}", word_counter.document.content.len());

   drop(text_viewer);
   println!("Strong reference count is {}", Rc::strong_count(&shared_document));

   drop(word_counter);
   println!("Strong reference count is {}", Rc::strong_count(&shared_document));
}
