package main

import "fmt"

func createCheck() func(int) {
	sum := 0 // Тут копим сумму

	return func(price int) {
		sum += price
		fmt.Println(sum)
	}

}

// 3. Главная функция (отдельно!)
func main() {
	// Тут используем
	check := createCheck()

	check(100)
	check(50)
}
