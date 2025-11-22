"""
------------------------------------------------------------------------------
Team Member 1 Name           : Chirantan Biswas
Team Member 1 Roll No        : 302411001002
Team Member 2 Name           : Gunjan Basak
Team Member 2 Roll No        : 302411001001
Team Member 3 Name           : Avijit Goswami
Team Member 3 Roll No        : 302411001005

Assignment     : Assignment 3 – Parallel Programming in Python
File Name      : A1_11_3.py

Input Required :
    1. Dimension of the square matrix (N)
    2. Number of parallel processes (num_procs)
    3. Modulo value to initialize matrix elements (mod_value)
    4. Print switch (print_switch: 1 = print matrices, 0 = do not print)

Output Generated :
    Matrix multiplication result (and optionally all matrices, if print_switch=1)
    Elapsed time for multiplication (excludes initialization)
    CPU statistics (see attached cpustat/sar output below)

Compilation :
    python3 -m py_compile A2_07_3.py  # Warning free

Execution Sequence :
    $ python3 A1_11_3.py 3000 4 1000 0
    # In a parallel terminal/shell, run:
    $ cpustat 1 5
    # Attached the resulting output below.

Sample Timing Output :
    Matrix multiplication completed in 64.47s (with 1 processes)
    Matrix multiplication completed in 32.75s (with 2 processes)
    Matrix multiplication completed in 21.82s (with 3 processes)
    Matrix multiplication completed in 16.44s (with 4 processes)
    Matrix multiplication completed in 13.68s (with 5 processes)
    Matrix multiplication completed in 11.47s (with 6 processes)
    Matrix multiplication completed in 14.65s (with 7 processes)

Sample CPU Utilization (cpustat output) :
     With 1 process:

      %CPU   %USR   %SYS     PID S  CPU    Time Task
    100.00 100.00   0.00   11292 R    8  55.01s python3
      1.00   1.00   0.00   11307 R    0   0.01s cpustat

     With 2 processes:

      %CPU   %USR   %SYS     PID S  CPU    Time Task
    100.00 100.00   0.00   11434 R    4  31.38s python3
    100.00 100.00   0.00   11433 R   11  31.36s python3

     With 3 processes:

      %CPU   %USR   %SYS     PID S  CPU    Time Task
    100.00 100.00   0.00   11506 R    6  21.19s python3
    100.00 100.00   0.00   11504 R   10  21.18s python3
    100.00 100.00   0.00   11505 R    0  21.18s python3

     With 4 processes:

      %CPU   %USR   %SYS     PID S  CPU    Time Task
    100.00 100.00   0.00   11575 R    4  16.36s python3
    100.00 100.00   0.00   11574 R    2  16.36s python3
    100.00 100.00   0.00   11573 R    0  16.36s python3
    100.00 100.00   0.00   11576 R    9  16.36s python3

     With 5 processes:

      %CPU   %USR   %SYS     PID S  CPU    Time Task
    100.00 100.00   0.00   11633 R    4  12.24s python3
    100.00 100.00   0.00   11630 R    6  12.24s python3
    100.00 100.00   0.00   11634 R    2  12.24s python3
    100.00 100.00   0.00   11631 R    9  12.25s python3
    100.00 100.00   0.00   11632 R   10  12.24s python3

     With 6 processes:

      %CPU   %USR   %SYS     PID S  CPU    Time Task
    100.00 100.00   0.00   11669 R    2  10.99s python3
    100.00 100.00   0.00   11673 R    1  10.99s python3
    100.00 100.00   0.00   11670 R    4  10.99s python3
    100.00 100.00   0.00   11671 R    9  10.99s python3
    100.00 100.00   0.00   11674 R   11  10.99s python3
    100.00 100.00   0.00   11672 R    7  10.99s python3
      1.00   0.00   1.00   11679 R    3   0.01s cpustat

     With 7 processes:

      %CPU   %USR   %SYS     PID S  CPU    Time Task
    100.00 100.00   0.00   11717 R    3   8.95s python3
    100.00 100.00   0.00   11721 R    2   8.95s python3
    100.00 100.00   0.00   11716 R   11   8.95s python3
    100.00 100.00   0.00   11715 R    4   8.94s python3
    100.00 100.00   0.00   11720 R    1   8.95s python3
    100.00 100.00   0.00   11718 R    9   8.95s python3
    100.00 100.00   0.00   11719 R    6   8.95s python3
      1.00   0.00   1.00   11724 R   10   0.01s cpustat

    ...


------------------------------------------------------------------------------
"""

# Imports
import sys
import time
from multiprocessing import Process, shared_memory, cpu_count
import numpy as np

def perror(msg):
    """Custom perror style routine for error reporting."""
    print(f"Error: {msg}", file=sys.stderr)

def worker(start_row, end_row, a_name, b_name, c_name, N):
    try:
        shm_a = shared_memory.SharedMemory(name=a_name)
        shm_b = shared_memory.SharedMemory(name=b_name)
        shm_c = shared_memory.SharedMemory(name=c_name)
        a = np.ndarray((N, N), dtype=np.uint32, buffer=shm_a.buf)
        b = np.ndarray((N, N), dtype=np.uint32, buffer=shm_b.buf)
        c = np.ndarray((N, N), dtype=np.uint32, buffer=shm_c.buf)
        # Compute matrix multiplication for assigned rows
        for i in range(start_row, end_row):
            c[i, :] = np.dot(a[i, :], b)
        shm_a.close()
        shm_b.close()
        shm_c.close()
    except Exception as e:
        perror(f'Worker failed: {e}')

def main():
    # ---------- Command Line Argument Handling ----------
    if len(sys.argv) != 5:
        perror("Usage: <filename> <matrix_dim> <num_procs> <mod_value> <print_switch>")
        sys.exit(1)
    try:
        N = int(sys.argv[1])
        num_procs = int(sys.argv[2])
        mod_value = int(sys.argv[3])
        print_switch = int(sys.argv[4])
    except ValueError:
        perror("Arguments must be integers.")
        sys.exit(1)
    if N < 1 or num_procs < 1 or mod_value < 1 or print_switch not in (0, 1):
        perror("Invalid argument values.")
        sys.exit(1)
    if num_procs > cpu_count():
        perror(f"num_procs ({num_procs}) exceeds physical CPU count ({cpu_count()})")
        sys.exit(1)

    # ---------- Matrix Initialization ----------
    try:
        a = np.random.randint(0, mod_value, size=(N, N), dtype=np.uint32)
        b = np.random.randint(0, mod_value, size=(N, N), dtype=np.uint32)
    except Exception as e:
        perror(f"Matrix allocation failed: {e}")
        sys.exit(1)

    # ---------- Shared Memory Buffers ----------
    try:
        shm_a = shared_memory.SharedMemory(create=True, size=a.nbytes)
        shm_b = shared_memory.SharedMemory(create=True, size=b.nbytes)
        shm_c = shared_memory.SharedMemory(create=True, size=a.nbytes)
        a_shm = np.ndarray(a.shape, dtype=a.dtype, buffer=shm_a.buf)
        b_shm = np.ndarray(b.shape, dtype=b.dtype, buffer=shm_b.buf)
        c_shm = np.ndarray(a.shape, dtype=a.dtype, buffer=shm_c.buf)
        a_shm[:] = a[:]
        b_shm[:] = b[:]
        c_shm[:] = 0
    except Exception as e:
        perror(f"Shared memory allocation failed: {e}")
        sys.exit(1)

    # ---------- Parallel Matrix Multiplication ----------
    start_time = time.perf_counter()
    rows_per_proc = N // num_procs
    processes = []
    for i in range(num_procs):
        start_row = i * rows_per_proc
        end_row = N if i == num_procs -1 else (i + 1) * rows_per_proc
        p = Process(target=worker, args=(start_row, end_row, shm_a.name, shm_b.name, shm_c.name, N))
        processes.append(p)
        p.start()
    for p in processes:
        p.join()
    end_time = time.perf_counter()

    elapsed = end_time - start_time
    print(f"Matrix multiplication completed in {elapsed:.2f}s (with {num_procs} processes)")

    # ---------- (Optional) Print Matrices ----------
    if print_switch == 1:
        print("Matrix A:")
        print(a)
        print("\nMatrix B:")
        print(b)
        print("\nResult Matrix (A x B):")
        print(c_shm)

    # ---------- Cleanup ----------
    shm_a.close()
    shm_a.unlink()
    shm_b.close()
    shm_b.unlink()
    shm_c.close()
    shm_c.unlink()

if __name__ == "__main__":
    main()
