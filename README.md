# Tetris

Классическая игра Тетрис, реализованная на языке C с использованием ncurses для отрисовки интерфейса.
- - -
## Структура проекта
```
├── brick_game
│   └── tetris
│       ├── backend.c
│       ├── backend.h
│       ├── fsm.c
│       ├── fsm.h
│       ├── helpers
│       │   ├── backend_helper.c
│       │   ├── backend_helper.h
│       │   └── backend_object.h
│       ├── include
│       │   ├── defines.h
│       │   └── object.h
│       └── tests
│           └── test.c
├── diagramma.pdf
├── docs
├── Doxyfile
├── dvi
│   └── documentation.tex
├── gui
│   └── cli
│       ├── frontend.c
│       └── frontend.h
├── main.c
├── Makefile
└── README.md
```
- - -
## Сборка и запуск

Убедитесь, что у вас установлены зависимости:
- `gcc`
- `make`
- `ncurses`
- `(для тестов) check и subunit`
- `(для покрытия) lcov`
- `(для стиля) clang-format`

#### Основные команды Makefile

- `make / make all` Сборка и установка проекта в build/
- `make install` Собрать бинарник игры tetris
- `make uninstall` Удалить собранные файлы (build/)
- `make clean` Очистить все артефакты сборки
- `make test` Скомпилировать и запустить unit-тесты
- `make gcov_report` Запустить тесты с покрытием кода и сгенерировать HTML-отчёт в report/
- `make dvi` Скомпилировать документацию (.tex → .pdf)
- `make dist` Создать архив дистрибутива tetris-1.0.tar.gz
- `make clang` Проверка форматирования кода через clang-format

Собрать и запустить тетрис
```bash
make
./build/tetris
```

Посмотреть покрытие тестов в папке report/index.html, после выполнения команды ниже
```bash
make gcov_report
```
#### Управление
```
- Стрелки ← → ↓ - перемещение фигур
- z - вращение фигуры  
- p - пауза  
- q — выйти из игры  
```
- - -
## Документация
Документация сделана при помощи Doxygen и находится в `docs/html/index.html`
Генерация html документации при необходимости
```bash
doxygen Doxyfile
```