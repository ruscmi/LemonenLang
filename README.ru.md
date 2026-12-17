# ⚠️ Проект находится в разработке, версия v0.5

== **Путь к [примерам для запуска](examples_code/)** ==

# 🍋 LemonenLang 

<p align="center">
	<img src="media/lmnlang_v2b.png" width="100%" alt="lmnlang banner">
</p>

Всем привет! 

Lmnlang (Lemonenlang) — это быстрый динамически типизированный скриптовый язык с автоматическим управлением памятью. 

== **[LemonenLang ДОКУМЕНТАЦИЯ](docs/baselevel/ru_docs/documentation.md)** ==

Что там сделано? 

- **Лексер** 
- **Парсер** 
- **AST-дерево** 
- **Интерпретатор** 
- **Раннер**
- **Библиотеки**
- **Графика**

Чтобы просматривать команды и изучать инструкции, введите следующее в мод REPL:

```lmnlang
man list
```

или просто просмотрите [мануал](src/manual.cpp)

Пример кода на данном языке:

```cpp
// easy example code give your operation system
lmuck("Hello,world!");
inpl = lmout("Inpline: ");
if(inpl == "GETOS") {
	lmport(system);sys_getos()
}else lmuck("Unknown!")
```

Язык обновляется ежедневно, и я работаю над этим самостоятельно. 

**Установка и компиляция.**

== **ДЛЯ LINUX** == 
Чтобы начать, скопируйте репозиторий и перейдите к нему. 

```bash 
git clone https://github.com/ruscmi/LemonenLang && cd LemonenLang
```

== **ДЛЯ ANDROID** ==

Вам необходимо скачать данные пакеты:
```bash
pkg install pkg-config readline cmake raylib
```

== **ДЛЯ LINUX** ==

Тут все зависит от вашего пакетного менеджера,вот список всего что необходимо установить: 
 raylib,readline,cmake
 
После этого просто запустите bash-скрипт, 
который скомпилирует всё необходимое для вас. 

```bash 
chmod +x builder.sh
./builder.sh
```
== **ДЛЯ WINDOWS** ==

пожалуйста запустите файл lemonen.exe

**Выполнение файлов и REPL** 

Для перехода в режим REPL (режим чтения цикла печати) 
Вам нужно зайти в каталог, где был скомпилирован код: 
```bash 
cd LemonenLang 
```
Если у вас есть проект в другом каталоге, запишите путь к нему:
 
НА WINDOWS 
```bash 
cd путь\к\директории 
``` 
НА LINUX 
```bash 
cd путь/к/директории 
``` 
Далее, когда вы окажетесь внутри LemonenLang, просто напишите: 

НА WINDOWS (powershell, к чёрту cmd) 
```bash
.\build\lmnlang.exe 
``` 
НА LINUX
```bash
./build/lmnlang 
```
будет работать ТОЛЬКО если файлы скомпилированы. 

Для запуска файлов используйте тот же принцип, 
но запишите путь к файлу и укажите флаг --file: 

НА LINUX 

```bash
./build/lmnlang --file путь/к/директории 
``` 
НА WINDOWS 

```bash
.\build\lmnlang.exe --file path\to\directory 
``` 
чтобы просмотреть руководства, вы можете ввести следующее внутри REPL: 

```lmnlang
man list
```

Но после обновления версии 0.2 вы можете просто запустить его командой в терминале:

ПРЕДУПРЕЖДЕНИЕ: это работает только если у вас unix подобная система.(в Windows запускайте lmnlang нажатием на файл)

```bash 
lmnlang 
``` 

Для открытия файлов: 

```bash 
lmnlang --file /path/to/directory 
```

!Предупреждение: Старый код на lmnlang может не работать из за обновления некоторых функций и фиксов багов
 
Спасибо, что прочитали туториал

# Logo

<p align="center">
	<img src="media/lmnlang_v2.png" width="50%" alt="lmnlang logo">
</p>

сделано в ibispaint (на телефоне)

🍋 Пока, лимоны!
