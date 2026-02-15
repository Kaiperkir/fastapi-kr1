<template>
  <div id="app">
    <header class="app-header">
      <h1>Vue 3 - Практика 27</h1>
      <p>Reactivity, списки, события и палитра цветов</p>
    </header>

    <nav class="navigation">
      <button @click="currentDemo = 'reactive'" :class="['nav-button', { active: currentDemo === 'reactive' }]">
        1. v-model и reactivity
      </button>
      <button @click="currentDemo = 'conditional'" :class="['nav-button', { active: currentDemo === 'conditional' }]">
        2. Списки и условия
      </button>
      <button @click="currentDemo = 'events'" :class="['nav-button', { active: currentDemo === 'events' }]">
        3. События и computed
      </button>
      <button @click="currentDemo = 'colors'" :class="['nav-button', { active: currentDemo === 'colors' }]">
        4. Палитра цветов
      </button>
    </nav>

    <main class="main-content">
      <ReactiveDemo v-if="currentDemo === 'reactive'" />
      <ConditionalListDemo v-else-if="currentDemo === 'conditional'" />
      <EventComputedDemo v-else-if="currentDemo === 'events'" />
      <ColorPalette v-else-if="currentDemo === 'colors'" />
      <div v-else class="welcome-message">
        <h2>Выберите демо сверху</h2>
        <p>Нажмите на одну из кнопок.</p>
      </div>
    </main>

    <footer class="app-footer">
      <p>Vue 3 Vite. Практика 27.</p>
    </footer>
  </div>
</template>

<script setup>
import { ref } from 'vue'
import ReactiveDemo from './components/ReactiveDemo.vue'
import ConditionalListDemo from './components/ConditionalListDemo.vue'
import EventComputedDemo from './components/EventComputedDemo.vue'
import ColorPalette from './components/ColorPalette.vue'

const currentDemo = ref('reactive')
</script>

<style>
* {
  margin: 0;
  padding: 0;
  box-sizing: border-box;
}

body {
  font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
  background-color: #f5f5f5;
  color: #333;
  line-height: 1.6;
}

#app {
  min-height: 100vh;
  display: flex;
  flex-direction: column;
}

.app-header {
  background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
  color: white;
  padding: 2rem;
  text-align: center;
}

.app-header h1 {
  margin-bottom: 0.5rem;
  font-size: 2.5rem;
}

.app-header p {
  opacity: 0.9;
  font-size: 1.1rem;
}

.navigation {
  display: flex;
  justify-content: center;
  gap: 1rem;
  padding: 1.5rem;
  background-color: white;
  box-shadow: 0 2px 10px rgba(0, 0, 0, 0.1);
  flex-wrap: wrap;
}

.nav-button {
  padding: 0.75rem 1.5rem;
  border: 2px solid #667eea;
  background-color: transparent;
  color: #667eea;
  border-radius: 25px;
  cursor: pointer;
  font-size: 1rem;
  transition: all 0.3s ease;
}

.nav-button:hover {
  background-color: #667eea;
  color: white;
  transform: translateY(-2px);
}

.nav-button.active {
  background-color: #667eea;
  color: white;
}

.main-content {
  flex: 1;
  padding: 2rem;
  max-width: 1200px;
  margin: 0 auto;
  width: 100%;
}

.welcome-message {
  text-align: center;
  padding: 4rem 2rem;
  color: #666;
}

.app-footer {
  background-color: #333;
  color: white;
  text-align: center;
  padding: 1rem;
  margin-top: auto;
}
</style>
