# CT30A3370 – System programming projects 1–3
Reference: LUT Moodle project specifications and https://github.com/remzi-arpacidusseau/ostep-projects (assignment source, not copied implementation). Implementation and report draft generated with ChatGPT; review course AI policy before submission.

On Linux with GCC and Python 3, run `python3 test.py` to compile all six utilities with `-std=c11 -Wall -Wextra -Werror` and run the regression tests. Each program can also be compiled individually using the same flags. See test-results.txt for the recorded Linux run.

Project 1: reverse [input [output]]; uses getline and a linked stack. Memory usage grows with input size.
Project 2: my-cat [file ...], my-grep searchterm [file ...], my-zip file1 [file2 ...], my-unzip file1 [file2 ...]. RLE uses native-endian signed 32-bit counts plus one byte; file boundaries are not preserved.
Project 3: wish [batchfile]; built-ins exit, cd, path; external commands via fork/execv/waitpid; > redirects stdout and stderr; & starts parallel commands. Uses standard error message for all shell errors. Additional distinct diagnostics not implemented because the base specification uses a single exact message.

Before submitting: publish this directory in a public GitHub repository, verify anonymous access, run tests yourself, add the actual repository URL and your name to the report, and follow LUT's AI disclosure rules.
