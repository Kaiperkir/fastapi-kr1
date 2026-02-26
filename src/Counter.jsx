import { useState } from "react";

function Counter() {
  const [count, setCount] = useState(0);

  const inc = () => setCount(count + 1);
  const dec = () => setCount(count - 1);
  const reset = () => setCount(0);

  return (
    <div className="counter">
      <h2>Счётчик</h2>
      <p><strong>{count}</strong></p>
      <div>
        <button onClick={dec}>-1</button>
        <button onClick={reset}>0</button>
        <button onClick={inc}>+1</button>
      </div>
    </div>
  );
}
export default Counter;
