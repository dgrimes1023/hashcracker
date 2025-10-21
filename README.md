# Hash Cracker

A high-performance distributed password hash cracking tool built with MPI for parallel processing. This tool performs brute-force attacks on SHA256-hashed passwords by distributing the workload across multiple processes.

**Author:** Daniel Grimes

## Overview

This project implements a parallel brute-force password cracker that:
- Uses SHA256 hashing with salt for password verification
- Distributes password generation and testing across multiple MPI processes
- Systematically generates password combinations from a given alphabet
- Efficiently searches through the password space to find matches

## Technology Stack

- **Language:** C
- **Parallel Computing:** OpenMPI (Message Passing Interface)
- **Cryptography:** SHA256 hashing with salt
- **Build System:** Make
- **Platform:** Linux

## Project Structure

```
|-- hash_cracker.c      # Main application logic and MPI coordination
|-- hash_cracker.h      # Function declarations and utility functions
|-- sha256.h           # SHA256 hashing implementation
|-- Makefile           # Build configuration
|-- test.*             # Test cases and validation scripts
|-- test.any           # Generic test runner script
|-- testhosts.sh       # Host configuration for distributed testing
`-- hosts.txt          # MPI host configuration file
```

## How It Works

1. **Input Processing**: Takes a salt, target hash, alphabet, and password length
2. **Work Distribution**: Divides the total password space among available MPI processes
3. **Password Generation**: Each process generates passwords systematically using `ix_to_password()`
4. **Hash Comparison**: Computes SHA256 hash for each generated password and compares with target
5. **Result Aggregation**: Uses MPI_Reduce to collect results from all processes
6. **Output**: Returns the password index and actual password if found

## Requirements

- OpenMPI library and compiler (`mpicc`)
- GCC compiler with standard libraries
- Linux environment

## Building and Running

### Build the Project

```bash
make
```

### Run Locally

```bash
# Basic usage with single process
echo "salt target_hash alphabet password_length" | mpiexec -n 1 ./hash_cracker

# Example with multiple processes
echo "foobar 9pHdGraWcEy3y.NvdzCOSfu0XalZhBWUgJ/iKxpdipC 01 8" | mpiexec -n 4 --oversubscribe ./hash_cracker
```

### Run Tests

```bash
make test
```

### Debug Mode

```bash
./hash_cracker -d
```

## Input Format

The program expects four space-separated parameters:
1. **Salt**: String used in hash generation
2. **Target Hash**: The SHA256 hash to crack
3. **Alphabet**: Characters to use for password generation (e.g., "01" for binary, "abc" for letters)
4. **Password Length**: Number of characters in the target password

## Performance Features

- **Parallel Processing**: Scales across multiple CPU cores/nodes
- **Efficient Search**: Systematic enumeration of password space
- **Early Termination**: Stops when password is found
- **Load Balancing**: Even distribution of work across processes

## Example Usage

```bash
# Crack a binary password of length 8
echo "foobar 9pHdGraWcEy3y.NvdzCOSfu0XalZhBWUgJ/iKxpdipC 01 8" | mpiexec -n 4 ./hash_cracker

# Expected output: "204 '11001100'"
```

## Distributed Execution

For running across multiple machines, configure the `hosts.txt` file with your cluster nodes and use:

```bash
mpiexec -hostfile hosts.txt -n <num_processes> ./hash_cracker
```

## Limitations

- Brute-force approach - computational complexity grows exponentially with password length
- Limited to SHA256 hashing algorithm
- Requires knowledge of alphabet used in original password
- Performance depends on available computational resources

## Educational Purpose

This project demonstrates:
- Parallel algorithm design and implementation
- MPI programming concepts
- Cryptographic hash functions
- Distributed computing principles
- Load balancing in parallel applications