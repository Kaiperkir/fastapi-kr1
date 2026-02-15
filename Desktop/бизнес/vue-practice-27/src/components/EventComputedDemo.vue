<template>
  <div class="demo-container">
    <h2>3. Таймер, события и computed</h2>

    <div class="timer-section">
      <h3>Таймер учебной сессии</h3>
      <div class="timer-display">{{ formatTime(elapsedTime) }}</div>
      <div class="timer-controls">
        <button class="timer-button start" @click="startTimer" :disabled="isRunning">Старт</button>
        <button class="timer-button pause" @click="pauseTimer" :disabled="!isRunning">Пауза</button>
        <button class="timer-button reset" @click="resetTimer">Сброс</button>
      </div>
    </div>

    <div class="sessions-section">
      <h3>Сессии</h3>

      <div v-if="studySessions.length === 0" class="no-sessions">
        <p>Пока нет записанных сессий.</p>
      </div>

      <div v-else class="sessions-list">
        <div
          v-for="session in sortedSessions"
          :key="session.id"
          class="session-item"
        >
          <div class="session-info">
            <span class="session-date">{{ formatDate(session.date) }}</span>
            <span class="session-duration">{{ formatTime(session.duration) }}</span>
          </div>
          <button class="delete-session" @click="removeSession(session.id)">×</button>
        </div>
      </div>

      <div class="sessions-stats">
        <p>Всего сессий: {{ totalSessions }}</p>
        <p>Общее время: {{ formatTime(totalStudyTime) }}</p>
        <p>Средняя длина: {{ formatTime(averageSessionTime) }}</p>
      </div>
    </div>

    <div class="quick-actions">
      <h3>Быстро добавить сессию</h3>
      <div class="action-buttons">
        <button class="action-button" @click.prevent="addQuickSession(30)">+30 минут</button>
        <button class="action-button" @click.prevent="addQuickSession(60)">+1 час</button>
        <button class="action-button special" @click.once="addOneTimeSession">
          Один раз +45 минут
        </button>
      </div>
    </div>
  </div>
</template>

<script setup>
import { ref, computed, onUnmounted } from 'vue'

const elapsedTime = ref(0)
const isRunning = ref(false)
const studySessions = ref([])
let timerInterval = null

const totalSessions = computed(() => studySessions.value.length)
const totalStudyTime = computed(() =>
  studySessions.value.reduce((total, s) => total + s.duration, 0)
)
const averageSessionTime = computed(() => {
  if (totalSessions.value === 0) return 0
  return Math.round(totalStudyTime.value / totalSessions.value)
})
const sortedSessions = computed(() =>
  [...studySessions.value].sort((a, b) => new Date(b.date) - new Date(a.date))
)

const startTimer = () => {
  if (isRunning.value) return
  isRunning.value = true
  timerInterval = setInterval(() => {
    elapsedTime.value += 1
  }, 1000)
}

const pauseTimer = () => {
  isRunning.value = false
  if (timerInterval) {
    clearInterval(timerInterval)
    timerInterval = null
  }
}

const resetTimer = () => {
  pauseTimer()
  if (elapsedTime.value > 0) {
    studySessions.value.push({
      id: Date.now(),
      date: new Date().toISOString(),
      duration: elapsedTime.value
    })
  }
  elapsedTime.value = 0
}

const removeSession = (id) => {
  studySessions.value = studySessions.value.filter(s => s.id !== id)
}

const addQuickSession = (minutes) => {
  const duration = minutes * 60
  studySessions.value.push({
    id: Date.now(),
    date: new Date().toISOString(),
    duration
  })
}

const addOneTimeSession = () => {
  addQuickSession(45)
  alert('Эта кнопка сработала один раз (.once)')
}

const formatTime = (seconds) => {
  const mins = Math.floor(seconds / 60)
  const secs = seconds % 60
  return mins.toString().padStart(2, '0') + ':' + secs.toString().padStart(2, '0')
}

const formatDate = (str) => new Date(str).toLocaleString('ru-RU')

onUnmounted(() => {
  if (timerInterval) clearInterval(timerInterval)
})
</script>

<style scoped>
.demo-container {
  max-width: 600px;
  margin: 20px auto;
  padding: 20px;
}
</style>
