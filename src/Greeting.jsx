function Greeting() {
  const userName = "Кирилл";
  const currentHour = new Date().getHours();
  let timeOfDay =
    currentHour < 12 ? "Доброе утро" :
    currentHour < 18 ? "Добрый день" :
    "Добрый вечер";

  return (
    <div className="greeting">
      <h1>{timeOfDay}, {userName}!</h1>
      <p>Практика 19–20: React, JSX и useState.</p>
    </div>
  );
}
export default Greeting;
