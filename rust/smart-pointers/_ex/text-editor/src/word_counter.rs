use crate::document::Document;
use std::rc::Rc;

pub struct WordCounter
{
   pub document: Rc<Document>,
}
