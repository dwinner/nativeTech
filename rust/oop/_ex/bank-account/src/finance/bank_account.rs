pub struct BankAccount
{
   balance: i32,
}

impl BankAccount
{
   pub fn deposit(&mut self, amount: i32)
   {
      self.balance += amount;
   }

   pub fn new() -> Self
   {
      Self {
         balance: i32::default(),
      }
   }

   pub fn balance(&self) -> i32
   {
      self.balance
   }
}
