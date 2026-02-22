# Infix-Postfix Library

A robust C++ library for converting and handling mathematical expressions (Infix and Postfix). This project features a custom-built templated stack and is optimized for cross-platform development using a `Makefile`.

## 🚀 Key Features

* **Templated Stack (`MyStack<T>`)**: A custom dynamic stack implementation that supports multiple data types (e.g., `char` for operators and `std::string` for building expressions).
* **Encapsulation**: All core logic is safely wrapped in the `MyLib` namespace to avoid naming conflicts with the Standard Template Library (STL).
* **Error Handling**: Built-in safety using `std::runtime_error` to handle stack overflow and underflow conditions gracefully.
* **Const Correctness**: Optimized method signatures (like `peek()` and `isEmpty()`) ensure object state safety.

## 📁 Project Structure

* **MyLib.h**: Header file containing the templated `MyStack` and `Implementation` class declarations.
* **MyLib.cpp**: Implementation of the expression conversion logic.
* **main.cpp**: Entry point for testing library functionality.
* **Makefile**: Automated build script for compiling the project.

## 🛠 Compilation and Usage

This project uses a `Makefile` to simplify the build process.

### Build and Run
To compile and execute the program in one step:
```powershell
make run
```

### Manual Build
To compile the object files and the final executable:
```powershell
make
./converter
```

### Clean Build
To remove compiled object files and start fresh:
```powershell
make clean
```
