use crate::task::Task;

pub struct TaskManager
{
   tasks: Vec<Task>,
   next_id: u32,
}

impl TaskManager
{
   pub fn new() -> Self
   {
      TaskManager {
         tasks: vec![],
         next_id: 1,
      }
   }

   pub fn add_task(&mut self, description: String) -> u32
   {
      let new_task_id = self.next_id;
      self.tasks.push(Task {
         id: new_task_id,
         description,
         completed: false,
      });

      self.next_id += 1;
      new_task_id
   }

   pub fn mark_complete(&mut self, task_id: u32) -> Option<()>
   {
      let task = self.tasks.iter_mut().find(|task| task.id == task_id)?;
      task.completed = true;
      Some(())
   }

   pub fn get_task(&self, task_id: u32) -> Option<&Task>
   {
      self.tasks.iter().find(|&task| task.id == task_id)
   }

   pub fn list_pending_tasks(&self) -> Vec<&Task>
   {
      self.tasks.iter().filter(|&x| !x.completed).collect::<Vec<&Task>>()
   }

   pub fn remove_task(&mut self, task_id: u32) -> Option<Task>
   {
      match self.find_task(task_id)
      {
         Some(idx) =>
         {
            let task = self.tasks.swap_remove(idx);
            Some(task)
         }
         None => None,
      }
   }

   pub fn tasks(&self) -> &Vec<Task>
   {
      &self.tasks
   }

   pub fn next_id(&self) -> u32
   {
      self.next_id
   }

   fn find_task(&self, task_id: u32) -> Option<usize>
   {
      for (idx, task) in self.tasks.iter().enumerate()
      {
         if task.id == task_id
         {
            return Some(idx);
         }
      }

      None
   }
}
