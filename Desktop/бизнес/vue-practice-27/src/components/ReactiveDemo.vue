<template>
  <div class="demo-container">
    <h2>1. v-model и reactivity</h2>

    <div class="input-group">
      <label>Имя пользователя</label>
      <input v-model="userName" class="text-input" placeholder="Введите имя" />
      <p>Привет, <strong>{{ userName || 'гость' }}</strong>!</p>
    </div>

    <div class="input-group">
      <label>О себе</label>
      <textarea v-model="userBio" class="text-area" rows="3" placeholder="Пара слов о себе"></textarea>
      <p>Длина описания: {{ userBio.length }} символов</p>
    </div>

    <div class="input-group">
      <label>Любимая технология</label>
      <select v-model="selectedTech" class="select-input">
        <option value="vue">Vue.js</option>
        <option value="react">React</option>
        <option value="angular">Angular</option>
      </select>
      <p>Вы выбрали: {{ getTechName(selectedTech) }}</p>
    </div>

    <div class="input-group">
      <label>
        <input type="checkbox" v-model="isSubscribed" />
        Подписаться на новости
      </label>
      <p v-if="isSubscribed">Подписка активна ✅</p>
      <p v-else>Подписка не оформлена ❌</p>
    </div>

    <div class="input-group">
      <label>Уровень опыта</label>
      <div>
        <label><input type="radio" value="beginner" v-model="experienceLevel" /> Новичок</label>
        <label><input type="radio" value="intermediate" v-model="experienceLevel" /> Средний</label>
        <label><input type="radio" value="advanced" v-model="experienceLevel" /> Продвинутый</label>
      </div>
      <p>Ваш уровень: {{ getExperienceText(experienceLevel) }}</p>
    </div>
  </div>
</template>

<script setup>
import { ref } from 'vue'

const userName = ref('')
const userBio = ref('')
const selectedTech = ref('vue')
const isSubscribed = ref(false)
const experienceLevel = ref('beginner')

const getTechName = (tech) => {
  const map = { vue: 'Vue.js', react: 'React', angular: 'Angular' }
  return map[tech] || 'Не выбрано'
}

const getExperienceText = (level) => {
  const map = {
    beginner: 'Новичок',
    intermediate: 'Средний',
    advanced: 'Продвинутый'
  }
  return map[level] || 'Не указан'
}
</script>

<style scoped>
.demo-container {
  max-width: 600px;
  margin: 20px auto;
  padding: 20px;
  border: 1px solid #ddd;
  border-radius: 8px;
  background-color: #f9f9f9;
}
.input-group {
  margin-bottom: 20px;
}
.text-input,
.text-area,
.select-input {
  width: 100%;
  padding: 8px;
  border: 1px solid #ccc;
  border-radius: 4px;
}
</style>
