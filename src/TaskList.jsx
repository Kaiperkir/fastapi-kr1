function TaskList() {
  const tasks = [
    { id: 1, title: "Разобраться с Vite", completed: true },
    { id: 2, title: "Сделать компоненты", completed: false },
    { id: 3, title: "Залить на GitHub", completed: false },
  ];

  return (
    <div className="task-list">
      <h2>Задачи</h2>
      <ul>
        {tasks.map(task => (
          <li
            key={task.id}
            className={task.completed ? "completed" : "pending"}
          >
            <span>{task.title}</span>
          </li>
        ))}
      </ul>
    </div>
  );
}
export default TaskList;
