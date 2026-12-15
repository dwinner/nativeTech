use crate::finance::bank_account::BankAccount;

pub mod finance;

fn main()
{
   let mut bank_account = BankAccount::new();
   bank_account.deposit(100);
   println!("Current balance: {}", bank_account.balance());
}
