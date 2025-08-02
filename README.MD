
---

# ⚡ Parallel Matrix Multiplication in C using Pthreads

This project demonstrates how to perform **matrix multiplication** efficiently using **POSIX threads (pthreads)** in C. It utilizes multiple threads to divide and conquer the task of multiplying two matrices, significantly improving performance on multi-core processors.

---

## 🚀 Features

* **🔁 Parallel Execution**: Uses `pthread` to perform concurrent matrix computations.
* **📥 Interactive Input**: Users input matrix dimensions and elements via the console.
* **🧠 Smart Thread Distribution**: Dynamically determines and allocates rows based on available CPU cores.
* **📊 Thread Debug Info**: Each thread prints its ID and the rows it's handling for traceability.
* **🧹 Memory Managed**: All dynamically allocated memory is freed after execution.

---

## 🛠️ How It Works

### 💼 `main()`

* Handles user input for **Matrix A** and **Matrix B**.
* Validates that the dimensions allow multiplication.
* Determines available processor cores (`sysconf(_SC_NPROCESSORS_ONLN)`).
* Distributes rows of the result matrix across multiple threads.
* Creates and starts threads with assigned row ranges.
* Waits for all threads to complete via `pthread_join()`.

### 🔁 `multiplyMatrix()`

* Each thread performs multiplication on **a specific range of rows**.
* Computes the values for its assigned portion of the result matrix.
* Prints its status and thread ID before and after processing.

---

## 💻 Getting Started

### ✅ Prerequisites

* GCC compiler with `pthread` support
* Compatible OS:

    * **Linux / macOS / WSL (Windows Subsystem for Linux)**
    * **Windows** with **MinGW-w64**

---

## 🧑‍💻 Compilation & Execution

### 🔷 On **Linux/macOS/WSL**

```bash
  gcc -o matrix_mult matrix_mult.c -lpthread
  ./matrix_mult
```

### 🟦 On **Windows (MinGW-w64)**

1. Install [MinGW-w64](https://www.mingw-w64.org/).
2. Open **Command Prompt** or **PowerShell**.
3. Compile the program:

   ```bash
   gcc -o matrix_mult.exe matrix_mult.c -lpthread
   ```
4. Run it:

   ```bash
   matrix_mult.exe
   ```

---

## 🖥️ Sample Output

```
----------------------------------------
Enter the number of rows for Matrix A: 2
Enter the number of columns for Matrix A: 2
Enter the elements for Matrix A:
Enter elements for row 1:
1
1
Enter elements for row 2:
2
2

You entered the following Matrix A:
1       1
2       2
----------------------------------------
Enter the number of rows for Matrix B: 2
Enter the number of columns for Matrix B: 3
Enter the elements for Matrix B:
Enter elements for row 1:
3
3
3
Enter elements for row 2:
4
4
4

You entered the following Matrix B:
3       3       3
4       4       4
----------------------------------------
Thread started:
ID: 137783117084352
Assigned rows: 0 to 0
----------------------------------------
----------------------------------------
Thread finished:
ID: 137783117084352
----------------------------------------
----------------------------------------
Thread started:
ID: 137783108691648
Assigned rows: 1 to 1
----------------------------------------
----------------------------------------
Thread finished:
ID: 137783108691648
----------------------------------------

All threads have completed the calculations.
Final Result of Matrix A * Matrix B:
7       7       7
14      14      14

```

---

## 🧹 Memory Management

All allocated memory for matrices is released before the program exits.

---

## 🤝 Contributing

Have an idea to improve thread balancing or matrix generation?
Feel free to fork the repo, submit pull requests, or raise issues!

---

## 📄 License

This project is licensed under the **MIT License**.

---
