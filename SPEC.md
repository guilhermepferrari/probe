# probe — v1 Specification

## 1. Overview

`probe` is a command-line tool that tests TCP connectivity to a given 
host and port.

It performs a single connection attempt, measures the time required to 
establish the connection, and reports the result in a simple, 
script-friendly format suitable for use in shell pipelines.

---

## 2. Scope

### Included in v1

* TCP connectivity checks
* Hostname resolution (IPv4 and IPv6 via system resolver)
* Fixed connection timeout
* Elapsed time measurement (milliseconds)
* Deterministic, parseable output
* POSIX-compatible CLI behavior

### Explicitly NOT included

* UDP support
* HTTP or application-layer protocols
* Command-line flags or options
* Parallel or batch execution
* Interactive mode
* Configuration files
* Retries or persistent connections

---

## 3. Command Interface

### Usage

```
probe tcp <host>:<port>
```

### Examples

```
probe tcp google.com:80
probe tcp 127.0.0.1:22
probe tcp localhost:5432
```

---

## 4. Input Rules

* `<host>` may be:

  * A valid hostname (e.g., `google.com`)
  * An IPv4 address (e.g., `127.0.0.1`)
  * An IPv6 address (e.g., `::1`)

* `<port>` must be:

  * A base-10 integer
  * In the range `1–65535`

* The `<host>` and `<port>` must be separated by a single colon (`:`)

### Invalid Input

Any of the following conditions MUST result in:

* Error message printed to `stderr`
* Exit code `2`

Invalid cases include:

* Missing arguments
* Unknown protocol (anything other than `tcp`)
* Missing `:` separator
* Non-numeric port
* Port out of valid range

---

## 5. Behavior

When executed, `probe` MUST perform the following steps:

1. Parse command-line arguments
2. Validate input format
3. Resolve `<host>` using system DNS (`getaddrinfo`)
4. Attempt to establish a TCP connection to `<host>:<port>`
5. Enforce a fixed timeout of **3 seconds**
6. Measure elapsed time from connection start to success/failure
7. Close any opened socket
8. Print result to `stdout` (success or failure)
9. Exit with appropriate exit code

---

## 6. Output Format

### General Rules

* All output MUST be written to `stdout` (except usage errors)
* Output MUST be a single line
* Output MUST NOT include extra whitespace or formatting
* Output MUST be stable and parseable

---

### Success Output

```
OK tcp <host>:<port> <time_ms>ms
```

#### Example

```
OK tcp google.com:80 34ms
```

---

### Failure Output

```
FAIL tcp <host>:<port> <reason>
```

#### Allowed `<reason>` values

* `timeout` → connection attempt exceeded 3 seconds
* `refused` → connection actively refused by target
* `dns_error` → hostname resolution failed
* `unknown` → any other error condition

#### Examples

```
FAIL tcp google.com:81 timeout
FAIL tcp localhost:9999 refused
FAIL tcp invalid.host:80 dns_error
```

---

## 7. Exit Codes

| Code | Meaning                   |
| ---- | ------------------------- |
| 0    | Connection successful     |
| 1    | Connection failed         |
| 2    | Invalid usage / bad input |

---

## 8. Timing

* Time MUST be measured in milliseconds (`ms`)
* Time MUST represent the duration of the connection attempt only
* Time MUST be an integer (no decimals)

---

## 9. Error Handling

### Usage Errors

* Printed to `stderr`
* SHOULD include a brief usage message

Example:

```
Usage: probe tcp <host>:<port>
```

---

### Runtime Errors

* MUST NOT crash
* MUST map to a defined `<reason>` when possible
* MUST return exit code `1`

---

## 10. Non-Goals

This tool intentionally does NOT:

* Scan multiple ports
* Perform service detection
* Maintain open connections
* Replace tools like curl or netcat
* Provide detailed diagnostics beyond basic connectivity

---

## 11. Design Constraints

* Must be implemented in C
* Must rely only on standard/POSIX libraries
* Must compile and run on GNU/Linux
* Must follow standard UNIX conventions:

  * `stdout` for output
  * `stderr` for errors
  * meaningful exit codes

---

## 12. Definition of Done (v1)

The implementation is considered complete when:

* All behaviors described in this document are implemented
* Output format matches specification exactly
* Exit codes behave as specified
* Tool works correctly for both success and failure cases
* Tool can be used reliably in shell scripts

---

## 13. Example Usage in Shell

```
probe tcp localhost:5432 && echo "database is up"
```

```
if probe tcp api.local:8080; then
  echo "service healthy"
else
  echo "service down"
fi
```

---

