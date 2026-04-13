# 🔍 Process Inspector – C Project

A Process Inspector tool implemented in C that displays process information and memory layout using the Linux `/proc` filesystem.

---

## 📌 Description

This project allows the user to enter a Process ID (PID) and view:

- Basic process information  
- Memory layout of the process  

It reads data from the `/proc` filesystem to analyze process details.

---

## 🛠 Technologies Used

- Language: C  
- Compiler: GCC  
- Platform: Linux  

- Libraries:
  - `stdio.h`
  - `stdlib.h`
  - `string.h`
  - `unistd.h`

---

## 📂 Project Structure

```
Process_Inspector/
├── main.c
└── README.md
```

---

## ⚙️ Compilation and Execution

### Compile

```bash
gcc Marvellous_Process_Inspector.c -o inspector
```

### Run

```bash
./inspector
```

---

## ▶️ How It Works

1. User enters a PID.
2. Program reads:
   - `/proc/<PID>/status` → Process details  
   - `/proc/<PID>/maps` → Memory layout  
3. Displays:
   - Process name, PID, state, threads  
   - Memory segments with size and type  

---

## 📋 Features

- Process information display  
- Memory layout analysis  
- Section classification (TEXT, DATA, HEAP, STACK, etc.)  
- Uses Linux `/proc` filesystem  

---

## 🧠 Concepts Used

- File handling (`fopen`, `fgets`)  
- Parsing system files  
- Linux `/proc` filesystem  
- Process memory layout  
- String handling  

---

## 👨‍💻 Author

**Shivam Rajendra Kale**
