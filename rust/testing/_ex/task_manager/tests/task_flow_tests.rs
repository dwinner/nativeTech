#[cfg(test)]
mod integration_tests
{
   use task_manager::task_manager::TaskManager;

   #[test]
   fn test_user_workflow()
   {
      let mut task_manager = TaskManager::new();
      let task_id_1 = task_manager.add_task("Buy beer".to_string());
      let task_id_2 = task_manager.add_task("Drink beer".to_string());

      let pending_tasks = task_manager.list_pending_tasks();
      let expected_len = 2;
      assert_eq!(pending_tasks.len(), expected_len);

      let opt_completed = task_manager.mark_complete(task_id_1);
      let pending_tasks = task_manager.list_pending_tasks();
      let expected_len = 1;
      assert!(opt_completed.is_some());
      assert_eq!(pending_tasks.len(), expected_len);

      let task_2 = task_manager.get_task(task_id_2);
      assert!(task_2.is_some());
      let task_2 = task_2.unwrap();
      assert_eq!(task_2.completed, false);
      assert_eq!(task_2.description, "Drink beer".to_string());

      let removed_task_opt = task_manager.remove_task(task_id_2);
      assert!(removed_task_opt.is_some());
      let task_opt_2 = task_manager.get_task(task_id_2);
      assert!(task_opt_2.is_none());

      let current_id = task_manager.next_id();
      let new_task_id = task_manager.add_task("get a pill".to_string());
      assert_eq!(current_id, new_task_id);
      assert_eq!(current_id + 1, task_manager.next_id());
   }
}
