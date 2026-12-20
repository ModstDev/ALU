# 8-Bit ALU (Arithmetic Logic Unit)

## Overview

This project implements an 8-bit Arithmetic Logic Unit (ALU) in C++. The ALU performs basic arithmetic and logical operations using manually implemented digital logic gates.

The implementation demonstrates fundamental computer architecture concepts, including Boolean logic, binary addition, multiplexers, decoders, bit shifting and arithmetic operations.

## Features

The ALU supports the following operations:

| Operation | Description | Control Code |
|---|---|---|
| No Operation | No operation performed | `000` |
| Equality | Checks whether A equals B | `001` |
| Subtraction | A - B | `011` |
| Shift | Left or right bit shifting | `101` |
| Addition | A + B | `110` |
| Multiplication | A * B | `111` |

## Components

The project is built from several smaller digital logic components:

- **Logic Gates:** NAND, OR, AND, NOT, XOR and NOR.
- **Half Adder:** Performs binary addition of two bits.
- **Full Adder:** Performs binary addition with a carry input.
- **4-to-1 Multiplexer (MUX4X1):** Selects one of four input signals.
- **1-bit ALU (ALU1bit):** Performs individual bit-level operations.
- **3-to-8 Decoder:** Decodes three control bits into eight output signals.
- **8-bit Shifter:** Performs left and right bit shifting.
- **8-bit ALU:** Combines all components to perform arithmetic and logical operations.

## Operation Control

The ALU uses three control bits (`D[3]`) to select an operation.

| D[0] | D[1] | D[2] | Operation |
|---|---|---|---|
| 0 | 0 | 0 | No Operation |
| 0 | 0 | 1 | Equality |
| 0 | 1 | 0 | No Operation |
| 0 | 1 | 1 | Subtraction |
| 1 | 0 | 0 | No Operation |
| 1 | 0 | 1 | Shift |
| 1 | 1 | 0 | Addition |
| 1 | 1 | 1 | Multiplication |

**Note:** The control bits are passed to the decoder in the order `D[0]`, `D[1]`, `D[2]`.

## Shifting

The shifter operates on an 8-bit input:

- `cntrl = 0` – Shift left (`A << 1`).
- `cntrl = 1` – Shift right (`A >> 1`).

Bits shifted outside the 8-bit range are discarded, and zeros are shifted into the vacated positions.

## Flags

The ALU uses two output flags:

- **Carry Flag (`cflag`):** Indicates carry or borrow-related information in arithmetic operations and overflow information during multiplication.
- **Equality Flag (`F`):** Indicates whether the two 8-bit inputs are equal. `1