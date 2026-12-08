use crate::division_error::DivisionError;

mod division_error;

fn main()
{
   let err_case = safe_divide(5.0, 0.0);
   let ok_case = safe_divide(5.0, 2.5);

   match err_case
   {
      Ok(val) =>
      {
         println!("Result: {}", val);
      }
      Err(err) =>
      {
         println!("Error: {}", err);
      }
   }

   match ok_case
   {
      Ok(val) =>
      {
         println!("Result: {}", val);
      }
      Err(err) =>
      {
         println!("Error: {}", err);
      }
   }
}

fn safe_divide(dividend: f64, divider: f64) -> Result<f64, DivisionError>
{
   if divider == 0.0
   {
      Err(DivisionError::DivisionByZero)
   }
   else
   {
      Ok(dividend / divider)
   }
}
