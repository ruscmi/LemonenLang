# ⚠️ The project is under development,version v0.5

== **Russian [README.ru](README.ru.md)** ==

== **Path to [examples_files](examples_code/)** ==
# 🍋 LemonenLang

<p align="center">
	<img src="media/lmnlang_v2b.png" width="100%" alt="lmnlang banner">
</p>

Hello everyone! 
Lmnlang(Lemonenlang) is a fast dynamically typed scripting language with automatic memory management. 

== **[LemonenLang DOCUMENTATION](docs/baselevel/en_docs/documentation.md)** ==

What has been done in it?

- **Lexer**
- **Parser**
- **AST-tree**
- **Interpreter**
- **Runner**
- **Libs**
- **GUI**

to view commands and learn through manuals, enter the following inside the REPL mod:

```lmnlang
man list
```

or see [manual](src/manual.cpp)

Example code:

```cpp
// easy example code give your operation system
lmuck("Hello,world!");
inpl = lmout("Inpline: ");
if(inpl == "GETOS") {
	lmport(system);sys_getos()
}else lmuck("Unknown!")
```

The language is updated daily and I try to work on it alone.

**Installation and compilation.**

== **FOR ANY SYSTEMS** ==
need a raylib for lmngui library and cmake for build

== **FOR LINUX** ==
Termux(Android) is also supported
To get started, copy the repository and go to it.

```bash
git clone https://github.com/ruscmi/LemonenLang && cd LemonenLang
```

== **FOR ANDROID** ==

Download this:
```bash
pkg install pkg-config raylib readline cmake
```

== **FOR LINUX** ==

This depends on your package manager; you need to install: readline, raylib, cmake

After that, just run the bash script, which will compile everything you need for you.

```bash
chmod +x builder.sh
./builder.sh
```
== **FOR WINDOWS** ==

please run lmnlang.exe

**Executing files and REPL**

in order to enter the REPL mode (Read Eval Print Loop mode) 
You need to go to the directory where the code was compiled:

```bash
cd LemonenLang
```
If you have a project in another directory, then write the path to it:

ON WINDOWS
```bash
cd path\to\directory
```
ON LINUX
```bash
cd path/to/directory
```
Next, when you are inside LemonenLang, simply write:

ON WINDOWS(powershell,fuck cmd)
```bash
.\build\lmnlang.exe
```
ON LINUX
```bash
./build/lmnlang
```
will ONLY work if the files is compiled

To run files, use the same principle, 
but write the path to the file and specify the --file flag:

ON LINUX
```bash
./build/lmnlang --file path/to/directory
```
ON WINDOWS
```bash
.\build\lmnlang.exe --file path\to\directory
```

But since the v0.2 update, you can run it simply with the command in the terminal:

WARNING: this work but your system is unix-like (in Windows for run interpreter press to lmnlang file)

```bash
lmnlang
```

for open files:

```bash
lmnlang --file /path/to/directory
```

!WARNING: Old code written in lmnlang might not work due to updates to certain functions and bug fixes.

thanks for reading tutorial

# Logo
<p align="center">
	<img src="media/lmnlang_v2.png" width="50%" alt="lmnlang logo">
</p>

made in ibispaint (mobile)

🍋 Goodbye,lemons! 
