import './App.css';
import Greeting from './Greeting';
import UserCard from './UserCard';
import TaskList from './TaskList';
import Counter from './Counter';
import RegistrationForm from './RegistrationForm';
import ColorPicker from './ColorPicker';

function App() {
  return (
    <div className="App">
      <Greeting />

      <UserCard
        name="Кирилл Перекальский"
        role="Студент ЭФБО-12-24"
        avatarUrl="https://via.placeholder.com/100"
        isOnline={true}
      />

      <TaskList />

      <Counter />

      <RegistrationForm />

      <ColorPicker />
    </div>
  );
}

export default App;
