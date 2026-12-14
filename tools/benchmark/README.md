# Benchmarking Tool for Chess Project

## Setup

To enable the benchmarking tool, add `tools/benchmark/py` to PYTHONPATH.
Then, the benchmarking tol is available via `python -m benchmark`.

## Get Status Information

The benchmarking tool can print status information. These contain

- The machine id (i.e., an identifier for the computer it runs on.) By default,
this is the hostname of the computer, but it can be configured.
- Information about the repository. The is current commit hash and the
information if uncommited changes are foound
- The list of available build configurations.

## Configuration

Take `tools/benchmark/py/config copy.example` as a template. Copy it to a file
`config.toml` in the `tools/benchmark/py/benchmark/` folder.

In the `[machine]` section, enter an identifier for your computer as the `id`.
In the `[benchmark]` section, you can list build configurations that should be
benchmarked.

## Running the Benchmark

Use the following command:

```sh
python -m benchmark run
```

Die Ergebnisse des benchmarks werden in einem separaten worktree abgelegt und
auch committed.
