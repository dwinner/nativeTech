use crate::order_status::OrderStatus;
use crate::product::Product;

#[derive(Debug)]
pub struct Order
{
   order_id: u32,
   product: Product,
   quantity: u32,
   status: OrderStatus,
}

impl Order
{
   pub fn new(order_id: u32, product: Product, quantity: u32) -> Self
   {
      Self {
         order_id,
         product,
         quantity,
         status: OrderStatus::Pending,
      }
   }

   pub fn update_status(&mut self, status: OrderStatus)
   {
      self.status = status;
   }
}
