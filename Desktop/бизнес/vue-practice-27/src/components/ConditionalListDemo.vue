<template>
  <div class="demo-container">
    <h2>2. Список технологий и условия</h2>

    <div class="add-form">
      <input
        v-model="newTechName"
        class="text-input"
        placeholder="Название технологии"
        @keyup.enter="addTechnology"
      />
      <button class="add-button" @click="addTechnology">Добавить</button>
    </div>

    <div class="controls">
      <button class="toggle-button" @click="showCompleted = !showCompleted">
        {{ showCompleted ? 'Скрыть выполненные' : 'Показать все' }}
      </button>
      <button
        class="toggle-button"
        @click="sortBy = sortBy === 'name' ? 'date' : 'name'"
      >
        Сортировать по: {{ sortBy === 'name' ? 'названию' : 'дате' }}
      </button>
    </div>

    <div v-if="technologies.length === 0" class="empty-state">
      <p>Список пуст. Добавьте первую технологию.</p>
    </div>

    <div v-else class="tech-list">
      <div
        v-for="tech in sortedTechnologies"
        :key="tech.id"
        class="tech-item"
        :class="{ completed: tech.completed }"
      >
        <div class="tech-info">
          <h3>{{ tech.name }}</h3>
          <span class="tech-date">{{ formatDate(tech.createdAt) }}</span>
        </div>
        <div class="tech-actions">
          <button
            v-show="!tech.completed"
            class="complete-button"
            @click="completeTechnology(tech.id)"
          >
            Выполнено
          </button>
          <button class="remove-button" @click="removeTechnology(tech.id)">
            Удалить
          </button>
        </div>
      </div>
    </div>

    <div class="stats">
      <h3>Статистика</h3>
      <p>Всего: {{ technologies.length }}</p>
      <p>Активных: {{ activeCount }}</p>
      <p>Выполненных: {{ completedCount }}</p>

      <div v-if="completedCount > 0" class="progress-section">
        <p>Прогресс: {{ progressPercentage }}%</p>
        <div class="progress-bar">
          <div class="progress-fill" :style="{ width: progressPercentage + '%' }"></div>
        </div>
      </div>
      <div v-else>
        <p>Пока нет выполненных задач.</p>
      </div>
    </div>
  </div>
</template>

<script setup>
import { ref, computed } from 'vue'

const newTechName = ref('')
const technologies = ref([
  { id: 1, name: 'Vue.js', completed: false, createdAt: new Date().toISOString() },
  { id: 2, name: 'React', completed: true, createdAt: new Date().toISOString() }
])

const showCompleted = ref(true)
const sortBy = ref('date')

const activeCount = computed(() => technologies.value.filter(t => !t.completed).length)
const completedCount = computed(() => technologies.value.filter(t => t.completed).length)

const progressPercentage = computed(() => {
  if (technologies.value.length === 0) return 0
  return Math.round((completedCount.value / technologies.value.length) * 100)
})

const sortedTechnologies = computed(() => {
  const list = showCompleted.value
    ? technologies.value
    : technologies.value.filter(t => !t.completed)

  return [...list].sort((a, b) => {
    if (sortBy.value === 'name') return a.name.localeCompare(b.name)
    return new Date(b.createdAt) - new Date(a.createdAt)
  })
})

const addTechnology = () => {
  if (!newTechName.value.trim()) return
  technologies.value.push({
    id: Date.now(),
    name: newTechName.value.trim(),
    completed: false,
    createdAt: new Date().toISOString()
  })
  newTechName.value = ''
}

const removeTechnology = (id) => {
  technologies.value = technologies.value.filter(t => t.id !== id)
}

const completeTechnology = (id) => {
  const tech = technologies.value.find(t => t.id === id)
  if (tech) tech.completed = true
}

const formatDate = (str) => new Date(str).toLocaleDateString('ru-RU')
</script>

<style scoped>
.demo-container {
  max-width: 600px;
  margin: 20px auto;
  padding: 20px;
}

.add-form {
  display: flex;
  gap: 10px;
  margin-bottom: 20px;
}

.text-input {
  flex: 1;
  padding: 8px;
  border: 1px solid #ccc;
  border-radius: 4px;
}

.add-button,
.toggle-button {
  padding: 8px 16px;
  background-color: #007bff;
  color: white;
  border: none;
  border-radius: 4px;
  cursor: pointer;
}

.controls {
  display: flex;
  gap: 10px;
  margin-bottom: 20px;
}

.tech-list {
  display: flex;
  flex-direction: column;
  gap: 10px;
}

.tech-item {
  display: flex;
  justify-content: space-between;
  align-items: center;
  padding: 15px;
  border: 1px solid #ddd;
  border-radius: 8px;
  background-color: white;
}

.tech-item.completed {
  background-color: #d4edda;
  border-color: #c3e6cb;
}

.tech-date {
  font-size: 12px;
  color: #666;
}

.tech-actions {
  display: flex;
  gap: 5px;
}

.complete-button {
  padding: 5px 10px;
  background-color: #28a745;
  color: white;
  border: none;
  border-radius: 4px;
  cursor: pointer;
}

.remove-button {
  padding: 5px 10px;
  background-color: #dc3545;
  color: white;
  border: none;
  border-radius: 4px;
  cursor: pointer;
}

.empty-state {
  text-align: center;
  padding: 40px;
  color: #666;
}

.stats {
  margin-top: 30px;
  padding: 20px;
  background-color: #f8f9fa;
  border-radius: 8px;
}

.progress-bar {
  width: 100%;
  height: 20px;
  background-color: #e9ecef;
  border-radius: 10px;
  overflow: hidden;
}

.progress-fill {
  height: 100%;
  background-color: #28a745;
  transition: width 0.3s ease;
}
</style>
