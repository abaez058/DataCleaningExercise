# Student Data Cleaning Tool

A robust C program that extracts and validates student information from messy, unstructured text files and outputs clean, structured CSV data.

## Overview

This tool parses unstructured text containing student records mixed with noise, separators, and irrelevant content, then extracts valid student information and exports it in a clean CSV format.

## Features

- **Intelligent Text Parsing**: Tokenizes and analyzes unstructured input files
- **Data Validation**: Validates multiple data fields including:
  - Student names (first and last name)
  - Panther IDs (FIU format: `FIU` + 5 digits)
  - Email addresses
  - Phone numbers (10 digits)
  - Department names
  - Academic year (Freshman, Sophomore, Junior, Senior, Graduate)
- **Noise Filtering**: Automatically removes separator lines, garbage text, and noise words
- **CSV Output**: Generates clean, structured CSV output suitable for further processing

## Requirements

- GCC compiler (C17 standard)
- POSIX-compliant system (Linux, macOS, WSL)

## Installation

Clone the repository and build the program:

```bash
git clone https://github.com/yourusername/student-data-cleaning.git
cd student-data-cleaning
make
```

## Usage

### Basic Usage

Run with default test file:
```bash
./data_cleaning
```

### With Custom Input File

```bash
./data_cleaning path/to/your/input.txt
```

### Example Input

```
STUDENT RECORDS
===============
John Doe FIU12345 johndoe@fiu.edu (305) 555-1234 Computer Science Sophomore
--- noise text here ---
Jane Smith FIU67890 jsmith@fiu.edu 3055559876 Engineering Junior
```

### Example Output

```
Student Name,PID,Email,Phone Number,Department,Year
====================================================
John Doe,FIU12345,johndoe@fiu.edu,3055551234,Computer Science,Sophomore
Jane Smith,FIU67890,jsmith@fiu.edu,3055559876,Engineering,Junior
```

## Data Format Specifications

| Field | Format | Example |
|-------|--------|---------|
| **Name** | First Last (alphabetic only) | `John Doe` |
| **PID** | FIU + 5 digits | `FIU12345` |
| **Email** | Standard email format | `student@fiu.edu` |
| **Phone** | 10 digits (formatting ignored) | `3055551234` |
| **Department** | 1-2 words (alphabetic) | `Computer Science` |
| **Year** | Freshman, Sophomore, Junior, Senior, Graduate | `Junior` |

## Build Commands

```bash
# Build the program
make

# Clean build artifacts
make clean

# Rebuild from scratch
make rebuild
```

## Compiler Flags

The project uses strict compilation flags for code quality:
- `-std=c17`: C17 standard compliance
- `-Wall -Wextra -Werror`: All warnings enabled and treated as errors
- `-g`: Debug symbols included
- `-O0`: No optimization (for debugging)

## Project Structure

```
.
├── data_cleaning.c    # Main source code
├── Makefile          # Build configuration
└── README.md         # This file
```

## How It Works

1. **Tokenization**: Reads entire file into buffer and splits into tokens
2. **Noise Removal**: Filters out separator lines and noise words
3. **Pattern Matching**: Identifies valid two-word names as student record anchors
4. **Field Extraction**: Scans following tokens for valid PID, email, phone, department, and year
5. **Validation**: Only outputs records with all required fields present and valid
6. **CSV Generation**: Formats validated records as CSV output

## Validation Rules

- **Names**: Must be exactly 2 alphabetic words, no noise words
- **PIDs**: Must start with "FIU" followed by exactly 5 digits
- **Emails**: Must contain exactly one '@' symbol
- **Phones**: Must contain exactly 10 digits (other characters ignored)
- **Departments**: 1-2 alphabetic words, not year keywords
- **Year**: Must match predefined academic year keywords (case-insensitive)

## Limitations

- Maximum 100 students per file
- Maximum 2048 characters per line
- Maximum 50KB total file size
- Assumes student records appear in relatively close proximity

## Author

**Andrew Baez**  
- PID: 6286900
- Email: abaez058@fiu.edu
- Institution: Florida International University

## License

This project was created as an academic assignment for FIU.

## Contributing

This is an academic project. If you find bugs or have suggestions, feel free to open an issue.

---

*Note: This tool was developed as part of a programming assignment at Florida International University.*
