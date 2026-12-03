# Threaded Merge Sort Experiments

## Host 1: Personal Laptop (WSL2)

- CPU: AMD Ryzen AI 9 HX 370 with Radeon 890M
- Cores: 12 cores, 24 logical processors
- Cache size:
    - L1 Data: 576 KiB
    - L1 Instruction: 384 KiB
    - L2: 12 MiB
    - L3: 16 MiB
- RAM: 15 GiB total in WSL2 (14 GiB available)
- Storage: 894 GiB total, 210 GiB available
- OS: Ubuntu 24.04.3 LTS (WSL2)
- Kernel: 6.6.87.2-microsoft-standard-WSL2
- Initial process count: 29

### Input data

The dataset consists of 100,000,000 randomly generated integers.
It was created using the provided numbers script:

```bash
./numbers 1 100000000 > hundred-million.txt
```

The resulting file was approximately 848 MiB and contained
100,000,001 lines, including the initial element count.
The same dataset was used for every trial on this host.

The original single-threaded merge sort implementation was
executed using:

```bash
./msort hundred-million.txt > /dev/null
```

Results:

- Running processes: 33
- Array reading time: 98.331490 seconds
- Sorting time: 34.489795 seconds
- Array printing time: 6.588364 seconds

The sorting time exceeds the required minimum of 10 seconds.

### Experiments

The approximate number of running processes was recorded before
each trial using `ps aux | wc -l`. Only the sorting portion was
used when calculating average runtimes and speedups.

#### 1 Thread

Command used to run experiment:
`MSORT_THREADS=1 ./tmsort hundred-million.txt > /dev/null`

Sorting portion timings:

1. 35.166693 seconds (36 running processes)
2. 35.212039 seconds (35 running processes)
3. 36.243821 seconds (35 running processes)
4. 35.806437 seconds (35 running processes)

Average sorting time: 35.607247 seconds

Speedup: 1.00x

#### 2 Threads

Command used to run experiment:
`MSORT_THREADS=2 ./tmsort hundred-million.txt > /dev/null`

Sorting portion timings:

1. 19.832267 seconds (35 running processes)
2. 21.059303 seconds (35 running processes)
3. 19.775141 seconds (35 running processes)
4. 20.077187 seconds (35 running processes)

Average sorting time: 20.185975 seconds

Speedup: 1.76x

#### 4 Threads

Command used to run experiment:
`MSORT_THREADS=4 ./tmsort hundred-million.txt > /dev/null`

Sorting portion timings:

1. 12.454544 seconds (35 running processes)
2. 12.077647 seconds (38 running processes)
3. 11.709772 seconds (36 running processes)
4. 12.498582 seconds (36 running processes)

Average sorting time: 12.185136 seconds

Speedup: 2.92x

#### 8 Threads

Command used to run experiment:
`MSORT_THREADS=8 ./tmsort hundred-million.txt > /dev/null`

Sorting portion timings:

1. 8.274359 seconds (36 running processes)
2. 7.616172 seconds (36 running processes)
3. 7.644317 seconds (36 running processes)
4. 8.941213 seconds (35 running processes)

Average sorting time: 8.119015 seconds

Speedup: 4.39x

#### 12 Threads

Command used to run experiment:
`MSORT_THREADS=12 ./tmsort hundred-million.txt > /dev/null`

Sorting portion timings:

1. 8.409329 seconds (35 running processes)
2. 7.909805 seconds (35 running processes)
3. 7.669753 seconds (35 running processes)
4. 7.830322 seconds (35 running processes)

Average sorting time: 7.954802 seconds

Speedup: 4.48x

#### 16 Threads

Command used to run experiment:
`MSORT_THREADS=16 ./tmsort hundred-million.txt > /dev/null`

Sorting portion timings:

1. 6.464035 seconds (35 running processes)
2. 5.975465 seconds (35 running processes)
3. 5.983847 seconds (35 running processes)
4. 6.481688 seconds (35 running processes)

Average sorting time: 6.226259 seconds

Speedup: 5.72x

#### 24 Threads

Command used to run experiment:
`MSORT_THREADS=24 ./tmsort hundred-million.txt > /dev/null`

Sorting portion timings:

1. 5.753042 seconds (35 running processes)
2. 5.897635 seconds (36 running processes)
3. 5.762300 seconds (36 running processes)
4. 6.025862 seconds (36 running processes)

Average sorting time: 5.859710 seconds

Speedup: 6.08x

#### 48 Threads

Command used to run experiment:
`MSORT_THREADS=48 ./tmsort hundred-million.txt > /dev/null`

Sorting portion timings:

1. 5.360091 seconds (36 running processes)
2. 5.354716 seconds (36 running processes)
3. 5.618775 seconds (35 running processes)
4. 5.507183 seconds (35 running processes)

Average sorting time: 5.460191 seconds

Speedup: 6.52x

#### 96 Threads

Command used to run experiment:
`MSORT_THREADS=96 ./tmsort hundred-million.txt > /dev/null`

Sorting portion timings:

1. 6.113651 seconds (31 running processes)
2. 4.083213 seconds (34 running processes)
3. 6.244892 seconds (35 running processes)
4. 6.391210 seconds (35 running processes)

Average sorting time: 5.708241 seconds

Speedup: 6.24x

### Summary of Host 1 Results

| Thread Count | Average Sorting Time (seconds) | Speedup |
|-------------:|-------------------------------:|--------:|
| 1            | 35.607247                      | 1.00x   |
| 2            | 20.185975                      | 1.76x   |
| 4            | 12.185136                      | 2.92x   |
| 8            | 8.119015                       | 4.39x   |
| 12           | 7.954802                       | 4.48x   |
| 16           | 6.226259                       | 5.72x   |
| 24           | 5.859710                       | 6.08x   |
| 48           | 5.460191                       | 6.52x   |
| 96           | 5.708241                       | 6.24x   |

Speedup is calculated by dividing the average sorting time of
the threaded implementation using one thread by the average
sorting time of the corresponding thread configuration.

## Host 2: Khoury Linux Server (login-students)

- CPU: Intel Xeon Silver 4214R @ 2.40 GHz
- Cores: 24 virtual CPUs, 24 logical processors
- Cache size:
    - L1 Data: 32 KiB
    - L1 Instruction: 32 KiB
    - L2: 1 MiB
    - L3: 16.5 MiB
- RAM: 156 GiB total, 139 GiB available
- Storage:
    - Shared NFS home filesystem: 3 TiB total, 661 GiB available
    - Local temporary filesystem: 6 GiB total, 4.5 GiB available
- OS: Rocky Linux 8.10 (Green Obsidian)
- Kernel: 4.18.0-553.154.1.el8_10.x86_64
- Virtualization: Xen
- Initial process count: 1,074

### Input data

The dataset consists of 100,000,000 randomly generated integers.
A private temporary directory was created on the server's local
filesystem using:

```bash
DATA_DIR=$(mktemp -d /tmp/assignment6.XXXXXX)
```

The dataset was created using the provided numbers script:

```bash
./numbers 1 100000000 > "$DATA_DIR/hundred-million.txt"
```

The resulting file was approximately 848 MiB and contained
100,000,001 lines, including the initial element count.

The same dataset was used for every trial on this host.
The datasets on both hosts were generated independently using
the same generation method and input size.

The original single-threaded merge sort implementation was
executed using:

```bash
MSORT_THREADS=1 ./msort "$DATA_DIR/hundred-million.txt" > /dev/null
```

Results:

- Running processes: Not recorded for the successful baseline
- Array reading time: 11.337900 seconds
- Sorting time: 24.646945 seconds
- Array printing time: 7.310269 seconds

The sorting time exceeds the required minimum of 10 seconds.

### Experiments

The approximate number of running processes was recorded before
each trial using `ps aux | wc -l`. Only the sorting portion was
used when calculating average runtimes and speedups.

#### 1 Thread

Command used to run experiment:
`MSORT_THREADS=1 ./tmsort "$DATA_DIR/hundred-million.txt" > /dev/null`

Sorting portion timings:

1. 25.241391 seconds (1080 running processes)
2. 25.186892 seconds (1075 running processes)
3. 25.671162 seconds (1075 running processes)
4. 25.019173 seconds (1074 running processes)

Average sorting time: 25.279654 seconds

Speedup: 1.00x

#### 2 Threads

Command used to run experiment:
`MSORT_THREADS=2 ./tmsort "$DATA_DIR/hundred-million.txt" > /dev/null`

Sorting portion timings:

1. 13.426982 seconds (1079 running processes)
2. 13.177565 seconds (1071 running processes)
3. 13.409538 seconds (1070 running processes)
4. 13.434155 seconds (1076 running processes)

Average sorting time: 13.362060 seconds

Speedup: 1.89x

#### 4 Threads

Command used to run experiment:
`MSORT_THREADS=4 ./tmsort "$DATA_DIR/hundred-million.txt" > /dev/null`

Sorting portion timings:

1. 7.598471 seconds (1077 running processes)
2. 7.501307 seconds (1077 running processes)
3. 7.561245 seconds (1080 running processes)
4. 7.540811 seconds (1075 running processes)

Average sorting time: 7.550458 seconds

Speedup: 3.35x

#### 8 Threads

Command used to run experiment:
`MSORT_THREADS=8 ./tmsort "$DATA_DIR/hundred-million.txt" > /dev/null`

Sorting portion timings:

1. 4.890640 seconds (1078 running processes)
2. 4.764790 seconds (1094 running processes)
3. 4.801296 seconds (1080 running processes)
4. 4.826307 seconds (1084 running processes)

Average sorting time: 4.820758 seconds

Speedup: 5.24x

#### 12 Threads

Command used to run experiment:
`MSORT_THREADS=12 ./tmsort "$DATA_DIR/hundred-million.txt" > /dev/null`

Sorting portion timings:

1. 4.932771 seconds (1107 running processes)
2. 4.765872 seconds (1113 running processes)
3. 4.720843 seconds (1113 running processes)
4. 4.685343 seconds (1107 running processes)

Average sorting time: 4.776207 seconds

Speedup: 5.29x

#### 16 Threads

Command used to run experiment:
`MSORT_THREADS=16 ./tmsort "$DATA_DIR/hundred-million.txt" > /dev/null`

Sorting portion timings:

1. 3.916112 seconds (1111 running processes)
2. 3.470608 seconds (1110 running processes)
3. 3.606853 seconds (1109 running processes)
4. 3.975568 seconds (1109 running processes)

Average sorting time: 3.742285 seconds

Speedup: 6.76x

#### 24 Threads

Command used to run experiment:
`MSORT_THREADS=24 ./tmsort "$DATA_DIR/hundred-million.txt" > /dev/null`

Sorting portion timings:

1. 3.726600 seconds (1109 running processes)
2. 3.706333 seconds (1105 running processes)
3. 3.697984 seconds (1100 running processes)
4. 3.699466 seconds (1110 running processes)

Average sorting time: 3.707596 seconds

Speedup: 6.82x

#### 48 Threads

Command used to run experiment:
`MSORT_THREADS=48 ./tmsort "$DATA_DIR/hundred-million.txt" > /dev/null`

Sorting portion timings:

1. 3.243611 seconds (1114 running processes)
2. 3.333631 seconds (1098 running processes)
3. 3.357292 seconds (1098 running processes)
4. 3.240688 seconds (1094 running processes)

Average sorting time: 3.293805 seconds

Speedup: 7.67x

#### 96 Threads

Command used to run experiment:
`MSORT_THREADS=96 ./tmsort "$DATA_DIR/hundred-million.txt" > /dev/null`

Sorting portion timings:

1. 3.133139 seconds (1082 running processes)
2. 3.164871 seconds (1084 running processes)
3. 3.126691 seconds (1078 running processes)
4. 3.174777 seconds (1078 running processes)

Average sorting time: 3.149870 seconds

Speedup: 8.03x

### Summary of Host 2 Results

| Thread Count | Average Sorting Time (seconds) | Speedup |
|-------------:|-------------------------------:|--------:|
| 1            | 25.279654                      | 1.00x   |
| 2            | 13.362060                      | 1.89x   |
| 4            | 7.550458                       | 3.35x   |
| 8            | 4.820758                       | 5.24x   |
| 12           | 4.776207                       | 5.29x   |
| 16           | 3.742285                       | 6.76x   |
| 24           | 3.707596                       | 6.82x   |
| 48           | 3.293805                       | 7.67x   |
| 96           | 3.149870                       | 8.03x   |

Speedup is calculated by dividing the average sorting time of
the threaded implementation using one thread by the average
sorting time of the corresponding thread configuration.

## Observations and Conclusions

### Host 1: Personal Laptop (WSL2)

Increasing the number of threads significantly reduced the
sorting time on Host 1. The average sorting time decreased
from 35.607247 seconds with one thread to 5.460191 seconds
with 48 threads, resulting in a speedup of approximately
6.52x and a runtime reduction of 84.67%.

However, the performance improvements became smaller as the
thread count increased. Increasing from 24 to 48 threads
reduced the average sorting time by approximately 6.82%,
while increasing from 48 to 96 threads increased the average
sorting time by approximately 4.54%.

The best observed performance occurred at 48 threads, which
is four times the number of reported CPU cores and twice the
number of logical processors.

The increase in sorting time at 96 threads suggests that the
overhead associated with managing additional threads may
eventually outweigh the benefits of parallelism. However,
variation between trials prevents establishing 48 threads
as the universally optimal configuration.

### Host 2: Khoury Linux Server

Host 2 also demonstrated significant performance improvements
as the number of threads increased. The average sorting time
decreased from 25.279654 seconds with one thread to 3.149870
seconds with 96 threads, resulting in a speedup of approximately
8.03x and a runtime reduction of 87.54%.

Similar to Host 1, the performance improvements became smaller
at higher thread counts. Increasing from 16 to 24 threads
reduced the average sorting time by less than 1%. Increasing
from 24 to 48 threads reduced the sorting time by approximately
11.16%, while increasing from 48 to 96 threads only reduced
the sorting time by approximately 4.37%.

The best observed performance occurred at 96 threads, which
is four times the number of virtual CPUs available to the
operating system. Although performance continued to improve
at 96 threads, the improvement was relatively small.
Additional experiments were not conducted because of
diminishing returns and consideration for other users on
the shared server.

Therefore, 96 threads was the fastest tested configuration,
but it cannot be established as the absolute optimal
thread count.

### Comparison Between Hosts

Both machines demonstrated that concurrent merge sort can
significantly outperform its single-threaded counterpart.

| Thread Count | Host 1 Average (s) | Host 2 Average (s) |
|-------------:|-------------------:|-------------------:|
| 1            | 35.607247          | 25.279654          |
| 2            | 20.185975          | 13.362060          |
| 4            | 12.185136          | 7.550458           |
| 8            | 8.119015           | 4.820758           |
| 12           | 7.954802           | 4.776207           |
| 16           | 6.226259           | 3.742285           |
| 24           | 5.859710           | 3.707596           |
| 48           | 5.460191           | 3.293805           |
| 96           | 5.708241           | 3.149870           |

Host 2 achieved lower average sorting times than Host 1 at
every tested thread count. Host 1 achieved a maximum observed
speedup of approximately 6.52x, while Host 2 achieved a
maximum observed speedup of approximately 8.03x.

At their respective fastest tested configurations, Host 1
completed the sorting portion in approximately 5.46 seconds,
while Host 2 completed it in approximately 3.15 seconds.

The original single-threaded implementation also performed
better on Host 2, completing the sorting portion in
24.646945 seconds compared to 34.489795 seconds on Host 1.

Although both machines expose 24 logical processors, their
processor configurations differ. Host 1 has 12 reported
cores with two hardware threads per core, while Host 2
exposes 24 virtual CPUs through Xen virtualization.
Differences in CPU architecture, memory bandwidth, cache
organization, virtualization, and operating system scheduling
may contribute to the differences in performance.

Host 2 also had substantially more running processes because
it is a shared server. However, the number of running
processes alone does not indicate how much CPU time those
processes consume.

The datasets on both hosts contained the same number of
integers and were generated using the same method, although
they were generated independently.

### Diminishing Returns and Thread Overhead

Both machines exhibited diminishing returns as the number
of threads increased. Creating additional threads does not
necessarily produce a proportional improvement in performance.

When the number of software threads exceeds the number of
available logical processors, the operating system must
schedule multiple threads on the same processors. This can
introduce additional scheduling and context-switching overhead.

Thread creation, synchronization through pthread_join,
cache contention, and memory bandwidth limitations may also
reduce the benefits of additional parallelism. Furthermore,
portions of the merge sort implementation remain sequential,
limiting the maximum achievable speedup.

These factors are possible explanations for the observed
behavior, although they were not measured independently
during the experiments.

Overall, the experiments demonstrate that multithreading
significantly improves merge sort performance, but the most
effective number of threads depends on the hardware,
execution environment, and overhead associated with parallel
execution. Increasing the number of threads indefinitely
does not guarantee continued performance improvements.