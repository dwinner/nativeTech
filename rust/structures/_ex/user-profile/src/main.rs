use crate::user_profile::UserProfile;

mod user_profile;

fn main()
{
   let mut user = UserProfile::new(
      String::from("johndoe"),
      String::from("johndoe@example.com"),
      30,
      String::from("89007890909"),
      String::from("Rev. street"),
   );

   println!("--- Initial Creation ---");
   println!("{:?}", user);

   user.deactivate();
   println!("\n--- After Deactivation ---");
   println!("After deactivation: {:?}", user);

   user.reactivate();
   println!("\n--- After Reactivation ---");
   println!("After reactivation: {:?}", user);

   user.set_phone_number("123456789");
   user.set_address("50 years of October");
   user.set_email("some@example.de");
   user.set_age(32);

   println!("Updated user: {:?}", user);
}
