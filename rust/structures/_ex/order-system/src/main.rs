use crate::order::Order;
use crate::order_status::OrderStatus;
use crate::product::Product;

pub mod order;
pub mod order_status;
pub mod product;

fn main()
{
   let product = Product {
      id: 12,
      name: String::from("Peter"),
      price: 45f32,
   };
   let mut order = Order::new(1, product, 7);
   println!("Current order: {:?}", order);
   order.update_status(OrderStatus::Processing);
   println!("Updated order: {:?}", order);
}
