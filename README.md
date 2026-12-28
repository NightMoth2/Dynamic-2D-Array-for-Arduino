# Dynamic 2D Array for Arduino
(This readme prepared by Copilot)

`Dynamic 2D Array for Arduino` is a lightweight C++ template class that creates
a two-dimensional array with dynamic dimensions on Arduino-compatible boards.
It allocates each row as a separate array and exposes the same `T` data type,
row count, and column count through simple methods.

The project is intended for sketches that need a 2D container whose dimensions
are known only at runtime. It is small enough for resource-constrained boards,
but applications must account for heap fragmentation and limited RAM.

## Features

- Supports any C++ data type used with the `Dynamic2DArr<T>` template.
- Creates separate storage for every row.
- Supports immediate construction or two-step global construction and local
  initialization.
- Provides indexed and getter-based access.
- Prints the complete array through `Serial`.
- Includes a working Arduino example.

## Project Files

| File | Purpose |
| --- | --- |
| `Dynamic2DArr.h` | Template class declaration and implementation |
| `Dynamic2DArr.cpp` | Header include for Arduino sketch compatibility |
| `Dynamic2DArray_Example.ino` | Demonstration sketch |
| `LICENSE` | GNU General Public License v3.0 |

## Installation

1. Download or clone this repository.
2. Copy `Dynamic2DArr.h` and `Dynamic2DArr.cpp` into the same folder as the
   Arduino sketch that uses them.
3. Include the header in the sketch:

   ```cpp
   #include "Dynamic2DArr.h"
   ```

The implementation is in the header file. Keeping the template implementation
there allows it to compile for different template types.

## Quick Start

The example below creates a 4-row, 3-column array of `double` values:

```cpp
#include "Dynamic2DArr.h"

void setup() {
  Serial.begin(9600);

  Dynamic2DArr<double> values(4, 3);

  values.setVal(0, 0, 11.5);
  values.setVal(2, 1, 32.5);

  Serial.println(values.getVal(0, 0));
  Serial.println(values.getRowsCnt());
  Serial.println(values.getColsCnt());
  values.dispArr();
}

void loop() {
}
```

The constructor fills every element with `7`. For example,
`Dynamic2DArr<double> values(4, 3);` creates 12 elements and initializes each
one to `7`.

`dispArr()` requires `Serial` to be initialized with `Serial.begin(...)`.
It prints one row per line and separates values with semicolons.

## Global and Local Initialization

Use the empty constructor for an object declared globally, then call `init()`
when dimensions become available:

```cpp
Dynamic2DArr<int> values;

void setup() {
  Serial.begin(9600);
  values.init(10, 5);
  values.setVal(0, 0, 42);
}

void loop() {
}
```

`init()` allocates the requested dimensions and initializes every element to
`0.0`. The assigned value is converted to the template type `T`.

## API Reference

| Method | Description |
| --- | --- |
| `Dynamic2DArr()` | Creates an empty object with zero dimensions |
| `Dynamic2DArr(int rows, int cols)` | Allocates and initializes an array with `7` in every element |
| `void init(int rows, int cols)` | Initializes an empty or existing object and fills it with `0.0` |
| `int getRowsCnt()` | Returns the number of rows |
| `int getColsCnt()` | Returns the number of columns |
| `void setVal(int row, int col, T value)` | Sets one element |
| `T getVal(int row, int col)` | Returns one element |
| `T** getArrPtr()` | Returns the underlying row-pointer array |
| `void dispArr()` | Prints the array through `Serial` |

Example output for a 4-by-3 array:

```text
7; 7; 7;
7; 7; 7;
7; 7; 7;
7; 7; 7;
```

## Reading the Example

`Dynamic2DArray_Example.ino` demonstrates:

1. Creating a `double` array with 4 rows and 3 columns.
2. Printing constructor defaults.
3. Filling the array with values.
4. Printing values with `dispArr()`.
5. Reading dimensions and values through the getter methods.

Open the `.ino` file in the Arduino IDE and upload it to an Arduino board.
Then open Serial Monitor at `9600` baud.

## Memory and Safety Notes

- The class uses dynamic heap allocation. Arduino boards have limited RAM,
  especially boards based on AVR microcontrollers.
- No bounds checking is performed by `setVal()` or `getVal()`. Row and column
  indices must satisfy `0 <= row < rows` and
  `0 <= col < cols`. Out-of-range access can corrupt memory or crash the
  sketch.
- Dimensions should be positive and are not validated by the constructor or
  `init()`.
- Do not call `init()` on an object that is already initialized. The current
  implementation does not release the existing rows and can leak memory.
- The returned pointer from `getArrPtr()` is owned by the `Dynamic2DArr`
  object. Do not delete it or use it after the object is destroyed.
- Avoid copying `Dynamic2DArr` objects. The class has no copy constructor or
  copy-assignment implementation; copying pointer members can create multiple
  owners for the same allocation.
- The destructor releases the allocated rows and row-pointer array when the
  object goes out of scope.

## Debug Mode

The header declares a disabled `DEBUG_MODE` option:

```cpp
//#define DEBUG_MODE
```

Remove `//` to enable constructor, allocation, and value-access debug messages
through `Serial`.

## License

This project is licensed under the [GNU General Public License v3.0](LICENSE).

## Further Reading

- [Original EEVblog forum discussion](https://www.eevblog.com/forum/microcontrollers/problem-arduino-template-class-for-dynamic-2d-array)
- [Template class reference](https://www.w3tutorials.net/blog/use-of-class-template-requires-template-argument-list/)

