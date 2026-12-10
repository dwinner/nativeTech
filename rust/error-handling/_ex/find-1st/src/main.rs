fn main()
{
   let numbers1 = [5, 12, 8, 15, 6];
   let numbers2 = [5, 8, 13, 9];
   let numbers3 = [1, 2, 3];

   let result1 = find_1st_greater_than_10(&numbers1);
   println!("Operation result on numbers1: {:?}", result1);

   let result2 = find_1st_greater_than_10(&numbers2);
   println!("Operation result on numbers2: {:?}", result2);

   let result3 = find_1st_greater_than_10(&numbers3);
   println!("Operation result on numbers3: {:?}", result3);

   let result1 = sum_1st_and_last_even(&numbers1);
   println!("Sum on numbers1: {:?}", result1);

   let result2 = sum_1st_and_last_even(&numbers2);
   println!("Sum on numbers2: {:?}", result2);

   let result3 = sum_1st_and_last_even(&numbers3);
   println!("Sum on numbers3: {:?}", result3);
}

fn find_1st_greater_than_10(slice: &[i32]) -> Option<i32>
{
   let found_el = slice.iter().copied().find(|&x| x > 10)?;
   Some(found_el)
}

fn sum_1st_and_last_even(slice: &[i32]) -> Option<i32>
{
   fn is_even(x: &&i32) -> bool
   {
      if *x % 2 == 0 { true } else { false }
   }

   let even_1st = slice.iter().find(is_even)?;
   let even_last = slice.iter().rev().find(is_even)?;

   Some(even_1st + even_last)
}
