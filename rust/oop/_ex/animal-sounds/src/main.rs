use crate::cat::Cat;
use crate::dog::Dog;
use crate::voice::Voice;

pub mod cat;
pub mod dog;
pub mod voice;

fn main()
{
   let dog = Dog {};
   let cat = Cat {};
   voice_1(&dog);
   voice_2(&cat);
}

fn voice_1<T>(voice_impl: &T)
where
   T: Voice,
{
   voice_impl.speak();
}

fn voice_2(voice_impl: &impl Voice)
{
   voice_impl.speak();
}
