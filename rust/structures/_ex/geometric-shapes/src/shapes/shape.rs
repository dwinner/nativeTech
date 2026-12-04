use crate::shapes::point::Point;

#[derive(Debug)]
pub enum Shape
{
   Circle
   {
      center: Point, radius: f64
   },
   Rectangle
   {
      top_left: Point, width: f64, height: f64
   },
}

impl Shape
{
   pub fn area(&self) -> f64
   {
      match self
      {
         Shape::Circle {
            center: _center,
            radius,
         } => std::f64::consts::PI * f64::powf(*radius, 2f64),
         Shape::Rectangle {
            top_left: _top_left,
            width,
            height,
         } => width * height,
      }
   }
}
