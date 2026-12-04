pub mod device;
pub mod status;

use crate::device::Device;
use crate::status::Status;

fn main()
{
   let device_id = 101;
   let device_name = String::from("Main Router");
   let device_ip = String::from("127.0.0.1");
   let device_location = String::from("LA");
   let mut router = Device::new(device_id, device_name, device_ip, device_location);

   println!("{}", router.get_status_message());

   router.set_status(Status::Connecting { attempts: 1 });
   println!("{}", router.get_status_message());

   router.set_status(Status::Online);
   println!("{}", router.get_status_message());

   // Debug print the whole struct
   println!("Current device state: {:?}", router);
   println!("{}", router.status().current_state());
}
