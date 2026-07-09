# PintOS Scheduler Enhancements

Implementation of multiple CPU scheduling mechanisms in the **PintOS** operating system as part of an Operating Systems course project. The project extends the default thread scheduler by introducing a non-busy-wait alarm clock, priority-based preemptive scheduling with priority donation, and the Multi-Level Feedback Queue Scheduler (MLFQS).

---

## Project Overview

This project focuses on enhancing the **Threads** subsystem of PintOS by implementing efficient scheduling algorithms and synchronization techniques. The major features include:

- Non-busy-wait Alarm Clock
- Priority-based Preemptive Scheduling
- Priority Donation
- Multi-Level Feedback Queue Scheduler (MLFQS)

---

## Features

### Alarm Clock

The default implementation of `timer_sleep()` relied on busy waiting, which wastes CPU cycles. This project replaces it with a blocking mechanism.

**Highlights**

- Sleeping threads are blocked instead of spinning.
- Threads are inserted into a sleep list along with their wake-up time.
- The timer interrupt wakes eligible threads automatically.
- Eliminates unnecessary CPU utilization.

**Modified Files**

- `timer.c`
- `thread.c`
- `thread.h`

---

### Priority-Based Scheduler

Implemented a fully preemptive priority scheduler.

**Highlights**

- Ready queue maintained in priority order.
- Highest-priority ready thread always executes first.
- Semaphore waiters are ordered by priority.
- Condition variable waiters are ordered by priority.
- Immediate preemption when a higher-priority thread becomes ready.

**Modified Files**

- `thread.c`
- `thread.h`
- `synch.c`
- `synch.h`

---

### Priority Donation

Implemented priority donation to solve the **priority inversion** problem.

**Highlights**

- Temporary priority inheritance for lock holders.
- Supports nested priority donation.
- Original priority restored after releasing locks.
- Added thread metadata:
  - `base_priority`
  - `waiting_on_lock`
  - `locks_held`

---

### Multi-Level Feedback Queue Scheduler (MLFQS)

Implemented PintOS's advanced scheduler.

**Highlights**

- Dynamically computes priorities using:
  - `recent_cpu`
  - `load_avg`
  - `nice`
- Uses **17.14 fixed-point arithmetic** because floating-point operations are unavailable inside the kernel.
- Automatically recalculates priorities during execution.
- Priority donation is disabled while MLFQS is enabled, following the PintOS specification.

**Modified Files**

- `thread.c`
- `thread.h`
- `fixed-point.h` *(new)*

---

# Test Results

The implementation successfully passes **22 out of 27** official PintOS test cases.

| Module | Passed | Total |
|---------|-------:|------:|
| Alarm Clock | 6 | 6 |
| Priority Scheduling | 5 | 5 |
| Priority Donation | 7 | 7 |
| MLFQS | 4 | 9 |
| **Overall** | **22** | **27** |

### Remaining Tests

The following long-running MLFQS tests exceed the execution time available in slower QEMU environments:

- `mlfqs-recent-1`
- `mlfqs-load-60`
- `mlfqs-load-avg`
- `mlfqs-fair-2`
- `mlfqs-fair-20`

The implementation successfully passes all shorter MLFQS validation tests:

- `mlfqs-load-1`
- `mlfqs-nice-2`
- `mlfqs-nice-10`
- `mlfqs-block`

---

# Building and Running

```bash
cd src/threads
make

cd build

# Run an individual test
pintos -- -q run alarm-single

# Execute the complete test suite
make check
```

### Requirements

- PintOS source code
- PintOS toolchain
- Cross compiler
- QEMU (or Bochs)

For more information about PintOS, visit the **[official PintOS website](https://pintos-os.org/)**.

---

# Project Structure

```text
src/
│
├── threads/      # Thread management, scheduling and synchronization
├── devices/      # Timer and device drivers
├── userprog/     # User program support
├── filesys/      # File system
├── vm/           # Virtual memory
├── lib/          # Shared libraries
└── tests/        # Official PintOS test suite
```

---

# Key Highlights

- Replaced busy waiting with efficient thread blocking.
- Implemented priority-based preemptive scheduling.
- Added nested priority donation.
- Implemented the PintOS Advanced Scheduler (MLFQS).
- Added fixed-point arithmetic support for kernel computations.
- Successfully passed all Alarm Clock, Priority Scheduling, and Priority Donation test suites.

---

# Technologies Used

- **C**
- **Operating Systems**
- **PintOS**
- **Thread Scheduling**
- **Synchronization**
- **Fixed-Point Arithmetic**
- **QEMU**
- **GNU Make**
- **Git**
- **GitHub**

---

# References

- **[PintOS Documentation](https://pintos-os.org/)**
- **[Stanford PintOS Project](https://pintos-os.org/pintos/pintos.html)**

---

# Author

**Ghanendar Jurasia**

Department of Computer Science & Engineering  
**Indian Institute of Technology (BHU), Varanasi**

GitHub: **[@CodeWithGhannu](https://github.com/CodeWithGhannu)**

---

⭐ If you found this project useful, consider giving the repository a **Star**.
