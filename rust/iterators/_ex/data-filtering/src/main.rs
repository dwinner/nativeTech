fn main()
{
   let input = vec!["Alice", "Bob", "Charlie", "David", "Eve"];
   let filtered = process_names(&input);
   println!("Origin: {:?}", input);
   println!("Filtered: {:?}", filtered);
}

fn process_names(names: &Vec<&str>) -> Vec<String>
{
   let filtered = names
      .iter()
      .filter(|&&name| name.len() >= 5)
      .map(|&name| name.to_uppercase())
      .collect::<Vec<String>>();

   filtered
}
