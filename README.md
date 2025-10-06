# Generic Finite State Machine (FSM)

A compile-time, template-based finite state machine implementation using modern C++ features including templates, concepts, and constexpr evaluation.

## Features

- **Compile-time State Machine**: Maximum performance through compile-time evaluation
- **Type Safety**: Uses C++20 concepts and strong typing to prevent runtime errors
- **Generic Design**: Template-based implementation works with any state and event types
- **Modern C++**: Leverages C++20 features for clean, expressive code
- **Zero Runtime Overhead**: State transitions and validations happen at compile time

## Requirements

- C++20 compatible compiler
- CMake 3.10.0 or higher
- GCC 15.2.0+ (configured in project)

## Building

### Using CMake Presets

The project includes a CMake preset for GCC 15.2.0:

```bash
# Configure using preset
cmake --preset "g++ 15.2"

# Build
cmake --build out/build/g++\ 15.2
```

### Manual Build

```bash
mkdir build
cd build
cmake ..
make
```

## Usage

Include the FSM header in your project:

```cpp
#include "fsm.hpp"
```

## Project Structure

```
├── fsm.hpp          # Main FSM implementation
├── test.cpp         # Unit tests and examples
├── CMakeLists.txt   # Build configuration
├── CMakePresets.json # Build presets
└── README.md        # This file
```

## Key Components

- **State Machine Template**: Generic FSM class template
- **Transition Table**: Compile-time transition definitions
- **Concepts**: Type constraints for states and events
- **Constexpr Evaluation**: Compile-time state validation

## Testing

The project includes CTest integration:

```bash
# Run tests
ctest --test-dir out/build/g++\ 15.2
```

## Design Goals

1. **Performance**: Zero runtime overhead through compile-time evaluation
2. **Safety**: Prevent invalid state transitions at compile time
3. **Flexibility**: Generic design supports any state/event types
4. **Maintainability**: Clean, modern C++ code using latest standards