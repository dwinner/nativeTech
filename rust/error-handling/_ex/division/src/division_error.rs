use thiserror::Error;

#[derive(Error, Debug)]
pub enum DivisionError
{
   #[error("Division by zero")]
   DivisionByZero,
}
