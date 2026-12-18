pub mod task;
pub mod task_manager;

#[cfg(test)]
mod tests
{
   use crate::task_manager::TaskManager;

   #[test]
   fn test_task_manager_new()
   {
      let sut = TaskManager::new();
      let expected = 1;

      assert!(sut.tasks().is_empty());
      let actual = sut.next_id();
      assert_eq!(actual, expected);
   }

   #[test]
   fn test_add_task()
   {
      let mut sut = TaskManager::new();
      let desc = "clean the table".to_string();
      let prev_id = sut.next_id();
      let prev_tasks_count = sut.tasks().len();

      let new_id = sut.add_task(desc);
      let new_task = sut.get_task(new_id);

      let current_id = sut.next_id();
      let current_tasks_len = sut.tasks().len();
      assert_eq!(prev_id + 1, current_id);
      assert_eq!(prev_id, new_id);
      assert_eq!(prev_tasks_count + 1, current_tasks_len);
      assert!(new_task.is_some());
      assert_eq!(new_id, new_task.unwrap().id);
      assert!(!new_task.unwrap().completed);
   }

   #[test]
   fn test_mark_complete()
   {
      let mut sut = TaskManager::new();
      let desc = String::from("clean the table");
      let new_id = sut.add_task(desc);
      let err_id = 0;

      let opt_ok = sut.mark_complete(new_id);
      let opt_err = sut.mark_complete(err_id);
      let opt_ok_again = sut.mark_complete(new_id);

      assert!(opt_ok.is_some());
      assert!(opt_err.is_none());
      assert!(opt_ok_again.is_some());
   }

   #[test]
   fn test_get_task()
   {
      let mut sut = TaskManager::new();
      let desc = String::from("clean the table");
      let new_id = sut.add_task(desc);
      let err_id = 0;

      let some = sut.get_task(new_id);
      let none = sut.get_task(err_id);

      assert!(some.is_some());
      assert!(none.is_none());
   }

   #[test]
   fn test_list_pending_tasks_no_tasks()
   {
      let sut = TaskManager::new();

      let pending = sut.list_pending_tasks();

      assert!(pending.is_empty());
   }

   #[test]
   fn test_list_pending_tasks_all_tasks_pending()
   {
      let mut sut = TaskManager::new();
      _ = sut.add_task(String::from("Wash the dishes"));
      _ = sut.add_task(String::from("Clean the floor"));
      _ = sut.add_task(String::from("Check the e-mail"));
      _ = sut.add_task(String::from("make to-do for tomorrow"));
      const EXPECTED: u32 = 4;

      let pending_tasks = sut.list_pending_tasks();
      let actual = pending_tasks.len();

      assert_eq!(EXPECTED as usize, actual);
   }

   #[test]
   fn test_list_pending_tasks_partially_completed()
   {
      let mut sut = TaskManager::new();
      let task_id_1 = sut.add_task(String::from("Wash the dishes"));
      let task_id_2 = sut.add_task(String::from("Clean the floor"));
      _ = sut.add_task(String::from("Check the e-mail"));
      _ = sut.add_task(String::from("make to-do for tomorrow"));
      let expected_pending = 2usize;
      let expected_completed = 2usize;

      let original_len = sut.list_pending_tasks().len();
      let opt_completed_1 = sut.mark_complete(task_id_1);
      let opt_completed_2 = sut.mark_complete(task_id_2);
      let remained_len = sut.list_pending_tasks().len();

      assert!(opt_completed_1.is_some());
      assert!(opt_completed_2.is_some());
      assert_eq!(remained_len, expected_pending);
      assert_eq!(original_len - remained_len, expected_completed);
   }

   #[test]
   fn test_list_pending_tasks_all_completed()
   {
      let mut sut = TaskManager::new();
      let task_id_1 = sut.add_task(String::from("Wash the dishes"));
      let task_id_2 = sut.add_task(String::from("Clean the floor"));
      let task_id_3 = sut.add_task(String::from("Check the e-mail"));
      let task_id_4 = sut.add_task(String::from("make to-do for tomorrow"));

      let opt_completed_1 = sut.mark_complete(task_id_1);
      let opt_completed_2 = sut.mark_complete(task_id_2);
      let opt_completed_3 = sut.mark_complete(task_id_3);
      let opt_completed_4 = sut.mark_complete(task_id_4);

      assert!(opt_completed_1.is_some());
      assert!(opt_completed_2.is_some());
      assert!(opt_completed_3.is_some());
      assert!(opt_completed_4.is_some());
      assert!(sut.list_pending_tasks().is_empty());
   }

   #[test]
   fn test_remove_task_existing()
   {
      let mut sut = TaskManager::new();
      let task_id = sut.add_task(String::from("Wash the dishes"));

      let removed_task = sut.remove_task(task_id);

      assert!(removed_task.is_some());
   }

   #[test]
   fn test_remove_task_non_existing()
   {
      let mut sut = TaskManager::new();
      let task_id = 0u32;

      let removed_task = sut.remove_task(task_id);

      assert!(removed_task.is_none());
   }

   #[test]
   fn test_remove_task_next_id()
   {
      let mut sut = TaskManager::new();
      let task_id = sut.add_task(String::from("Wash the dishes"));
      let expected = sut.next_id();

      _ = sut.remove_task(task_id);
      let actual = sut.next_id();

      assert_eq!(expected, actual);
   }
}
