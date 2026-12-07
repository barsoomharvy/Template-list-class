# Sorted Linked List Template (C++)

A generic, always-sorted singly linked list, `List<T>`, written from scratch in C++ with manual memory management. Items stay in order as they're inserted, using the item type's own `operator<`, so the same template works for any comparable type.

The repo includes two example item types, `NodeData` (a number and a letter) and `Employee` (read from data files), plus a demo program and a unit test suite.

## Operations

| Method | What it does |
|---|---|
| `insert(T*)` | Adds an item in sorted position. The list takes ownership of it. |
| `retrieve(target, T*&)` | Finds a matching item without removing it |
| `remove(target, T*&)` | Unlinks a matching item and hands ownership back to the caller |
| `merge(a, b)` | Combines two sorted lists into this one in O(n + m) by **relinking existing nodes**, with no copying. `a` and `b` are left empty. |
| `intersect(a, b)` | Builds a new sorted list of items found in both `a` and `b`, which are left unchanged |
| `buildList(file)` | Reads items from a file with `T::setData` |
| copy constructor, `operator=` | Deep copy |
| `==`, `!=` | Compare contents item by item |
| `<<` | Prints every item |

`merge` and `intersect` handle aliasing correctly. The receiving list can be one of the inputs (`a.merge(a, b)`), or both inputs can be the same list.

## Build and run

Requires `g++` with C++17.

```sh
make run      # builds and runs the demo
make test     # builds and runs the unit tests with AddressSanitizer
```

Demo output (excerpt):

```
== On both teams: intersect(teamA, teamB) ==
8396  59500  George Hayward
8529  60000  Harry smith
8559  57500  Mark Whine

== merge(teamA, teamB): one sorted list, inputs left empty ==
8390  60000  Clark Jackson
8539  57000  Donald Johnson
8396  59500  George Hayward
...
```

## Tests

`tests.cpp` has 17 unit tests covering sorted insertion, ownership on `remove`, deep copies (including empty and single-item lists), self-assignment, and every aliasing case of `merge` and `intersect`.

The tests are built with **AddressSanitizer and UndefinedBehaviorSanitizer**, so a use-after-free, double free, uninitialized pointer or memory leak fails the test even if the output happens to look right. Each test runs in its own process, so a crash in one doesn't hide the results of the others.

## Files

| File | Contents |
|---|---|
| `list.h` | The `List<T>` template (declaration and implementation) |
| `employee.h/.cpp` | Example item type: employee name, ID and salary, sorted by name |
| `nodedata.h/.cpp` | Example item type: number and letter |
| `demo.cpp` | Walkthrough of every operation |
| `tests.cpp` | Unit tests |
| `data/` | Sample employee files (`last-name first-name id salary`) |
