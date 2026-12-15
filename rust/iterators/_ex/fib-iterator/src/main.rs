fn main()
{
   for number in Fibonacci::new().take(10)
   {
      println!("{number}");
   }
}

struct Fibonacci
{
   current: u64,
   next: u64,
}

impl Fibonacci
{
   fn new() -> Self
   {
      Self { current: 0, next: 1 }
   }
}

impl Iterator for Fibonacci
{
   type Item = u64;

   fn next(&mut self) -> Option<Self::Item>
   {
      let value = self.current;
      let following = self.current.checked_add(self.next)?;

      self.current = self.next;
      self.next = following;
      
      Some(value)
   }
}
