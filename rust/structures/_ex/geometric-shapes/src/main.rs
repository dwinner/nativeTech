use crate::shapes::point::Point;
use crate::shapes::shape::Shape;

pub mod shapes;

fn main()
{
   let mut shapes = vec![];
   let circle = Shape::Circle {
      radius: 2f64,
      center: Point(0.5, 0.5),
   };
   shapes.push(circle);

   let rect = Shape::Rectangle {
      top_left: Point(7f64, 7f64),
      width: 2f64,
      height: 2f64,
   };
   shapes.push(rect);

   for shape in shapes.iter()
   {
      println!("Area: {}", shape.area());
      println!("Shape itself: {:?}", shape);
   }
}
