fn main()
{
   let point1 = (0.0, 0.0, 0.0);
   let point2 = (3.0, 4.0, 0.0);

   println!("The 3D distance between points is: {}", distance3d(point1, point2));
   println!("The 2D distance between points is: {}", distance2d(point1, point2));

   let red: u8 = 123;
   let green: u8 = 56;
   let blue: u8 = 201;
   let color: Color = Color(red, green, blue);
   println!("The hex color: {}", to_hex_str(color));

   let (id, name, salary) = destruct();
   println!("ID: {}. Name: {}. Salary: {}", id, name, salary);

   let point = Point(1.1, 2.2, 3.3);
   let translated_point = translate(&point, (0.1, 0.2, 0.3));
   println!("Translated point: {:?}", translated_point);
}

struct Color(u8, u8, u8);

#[derive(Debug)]
struct Point(f32, f32, f32);

fn translate(point: &Point, dx_vector: (f32, f32, f32)) -> Point
{
   Point(point.0 + dx_vector.0, point.1 + dx_vector.1, point.2 + dx_vector.2)
}

fn to_hex_str(color: Color) -> String
{
   format!("{:02x}{:02x}{:02x}", color.0, color.1, color.2)
}

fn destruct() -> (u32, String, f64)
{
   (1001, String::from("John Doe"), 75000.0)
}

fn distance3d(point1: (f64, f64, f64), point2: (f64, f64, f64)) -> f64
{
   let (x1, y1, z1) = point1;
   let (x2, y2, z2) = point2;

   let dx_sq = (x2 - x1).powi(2);
   let dy_sq = (y2 - y1).powi(2);
   let dz_sq = (z2 - z1).powi(2);

   (dx_sq + dy_sq + dz_sq).sqrt()
}

fn distance2d(point1: (f64, f64, f64), point2: (f64, f64, f64)) -> f64
{
   let (x1, y1, _) = point1;
   let (x2, y2, _) = point2;

   let dx_sq = (x2 - x1).powi(2);
   let dy_sq = (y2 - y1).powi(2);

   (dx_sq + dy_sq).sqrt()
}
