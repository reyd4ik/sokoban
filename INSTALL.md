# Установка и сборка

## Требования
- Компилятор с C++17
- CMake
- Git и доступ в интернет при первой конфигурации (для автоматической загрузки `raylib` через `FetchContent`)

## Сборка

1. Клонируйте репозиторий и перейдите в его папку:
   ```bash
   git clone <URL_репозитория>
   cd sokoban
   ```
2. Настройте проект:
   ```bash
   cmake -B build
   ```
3. Соберите игру:
   ```bash
   cmake --build build
   ```
Исполняемый файл появится в `build/Debug/sokoban.exe` 

## Если `FetchContent` не скачал `raylib`
- Удалите папку `build` и повторите `cmake -B build` при стабильном доступе к GitHub.
- Либо передайте локальную папку с исходниками `raylib`:
  ```bash
  cmake -B build -DFETCHCONTENT_SOURCE_DIR_RAYLIB=/путь/к/raylib
  cmake --build build
  ```