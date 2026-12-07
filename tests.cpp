// Unit tests for the List<T> template.
// Build and run with:  make test
// Each test is run in its own process by the Makefile so that a crash in
// one test doesn't hide the results of the others. Run one test with
// ./tests <name>, or every test in this process with ./tests.

#include <cstring>
#include <iostream>
#include <sstream>
#include <string>

#include "employee.h"
#include "list.h"

using namespace std;

static int failures = 0;

#define CHECK(cond)                                                        \
   do {                                                                    \
      if (!(cond)) {                                                       \
         cout << "    FAILED: " #cond " (line " << __LINE__ << ")" << endl; \
         failures++;                                                       \
      }                                                                    \
   } while (0)

// Builds a list of employees from last names; first name is always "A".
static void fill(List<Employee>& list, const string& lastNames) {
   istringstream in(lastNames);
   string last;
   while (in >> last) list.insert(new Employee(last, "A"));
}

// Returns the last names in list order, e.g. "a b c".
static string names(const List<Employee>& list) {
   ostringstream out;
   out << list;
   istringstream in(out.str());
   string result, id, salary, last, first;
   while (in >> id >> salary >> last >> first)
      result += (result.empty() ? "" : " ") + last;
   return result;
}

//----------------------------------------------------------------------------

static void insertKeepsSortedOrder() {
   List<Employee> list;
   fill(list, "d b a c");
   CHECK(names(list) == "a b c d");
}

static void retrieveFindsItems() {
   List<Employee> list;
   fill(list, "a b c");
   Employee* found = NULL;
   CHECK(list.retrieve(Employee("b", "A"), found));
   CHECK(found != NULL);
   CHECK(!list.retrieve(Employee("z", "A"), found));
   CHECK(found == NULL);
}

static void removeHandsOwnershipToCaller() {
   List<Employee> list;
   fill(list, "a b c");
   Employee* removed = NULL;
   CHECK(list.remove(Employee("b", "A"), removed));
   CHECK(removed != NULL && *removed == Employee("b", "A"));
   delete removed;  // the caller owns the removed item
   CHECK(list.remove(Employee("a", "A"), removed));  // removing the head
   delete removed;
   CHECK(names(list) == "c");
}

static void copyConstructorMakesDeepCopy() {
   List<Employee> original;
   fill(original, "a b c");
   List<Employee> copy(original);
   original.makeEmpty();
   CHECK(names(copy) == "a b c");
}

static void copyOfEmptyAndSingleItemLists() {
   List<Employee> empty;
   List<Employee> emptyCopy(empty);
   CHECK(emptyCopy.isEmpty());

   List<Employee> one;
   fill(one, "a");
   List<Employee> oneCopy(one);
   CHECK(names(oneCopy) == "a");
}

static void assignmentReplacesContents() {
   List<Employee> a, b;
   fill(a, "a b");
   fill(b, "x y z");
   a = b;
   CHECK(names(a) == "x y z");
   a = a;  // self-assignment is a no-op
   CHECK(names(a) == "x y z");
}

static void equalityComparesContents() {
   List<Employee> a, b, c;
   fill(a, "a b");
   fill(b, "a b");
   fill(c, "a c");
   CHECK(a == b);
   CHECK(a != c);
}

static void mergeIntoThirdList() {
   List<Employee> a, b, result;
   fill(a, "a c e");
   fill(b, "b d f");
   fill(result, "old");
   result.merge(a, b);
   CHECK(names(result) == "a b c d e f");
   CHECK(a.isEmpty());
   CHECK(b.isEmpty());
}

static void mergeIntoFirstParameter() {
   List<Employee> a, b;
   fill(a, "a c e");
   fill(b, "b d");
   a.merge(a, b);
   CHECK(names(a) == "a b c d e");
   CHECK(b.isEmpty());
}

static void mergeIntoSecondParameter() {
   List<Employee> a, b;
   fill(a, "b d");
   fill(b, "a c e");
   b.merge(a, b);
   CHECK(names(b) == "a b c d e");
   CHECK(a.isEmpty());
}

static void mergeKeepsDuplicates() {
   List<Employee> a, b, result;
   fill(a, "a b");
   fill(b, "a b");
   result.merge(a, b);
   CHECK(names(result) == "a a b b");
}

static void mergeEqualListIntoItself() {
   List<Employee> a, b;
   fill(a, "a b");
   fill(b, "a b");
   a.merge(a, b);
   CHECK(names(a) == "a a b b");
   CHECK(b.isEmpty());
}

static void mergeListWithItself() {
   List<Employee> a, result;
   fill(a, "a b");
   result.merge(a, a);
   CHECK(names(result) == "a b");
   CHECK(a.isEmpty());
   a.merge(a, a);  // all three the same: no change
   CHECK(a.isEmpty());
}

static void mergeWithEmptyList() {
   List<Employee> a, empty, result;
   fill(a, "a b");
   result.merge(a, empty);
   CHECK(names(result) == "a b");
   CHECK(a.isEmpty());
}

static void intersectFindsCommonItems() {
   List<Employee> a, b, result;
   fill(a, "a b c d");
   fill(b, "b d f");
   result.intersect(a, b);
   CHECK(names(result) == "b d");
   CHECK(names(a) == "a b c d");  // inputs are unchanged
   CHECK(names(b) == "b d f");
}

static void intersectWithNothingInCommon() {
   List<Employee> a, b, result;
   fill(a, "a b");
   fill(b, "c d");
   fill(result, "old");
   result.intersect(a, b);
   CHECK(result.isEmpty());
}

static void intersectIntoParameter() {
   List<Employee> a, b;
   fill(a, "a b c");
   fill(b, "b c d");
   a.intersect(a, b);
   CHECK(names(a) == "b c");
}

//----------------------------------------------------------------------------

struct Test {
   const char* name;
   void (*run)();
};

static const Test tests[] = {
   {"insertKeepsSortedOrder", insertKeepsSortedOrder},
   {"retrieveFindsItems", retrieveFindsItems},
   {"removeHandsOwnershipToCaller", removeHandsOwnershipToCaller},
   {"copyConstructorMakesDeepCopy", copyConstructorMakesDeepCopy},
   {"copyOfEmptyAndSingleItemLists", copyOfEmptyAndSingleItemLists},
   {"assignmentReplacesContents", assignmentReplacesContents},
   {"equalityComparesContents", equalityComparesContents},
   {"mergeIntoThirdList", mergeIntoThirdList},
   {"mergeIntoFirstParameter", mergeIntoFirstParameter},
   {"mergeIntoSecondParameter", mergeIntoSecondParameter},
   {"mergeKeepsDuplicates", mergeKeepsDuplicates},
   {"mergeEqualListIntoItself", mergeEqualListIntoItself},
   {"mergeListWithItself", mergeListWithItself},
   {"mergeWithEmptyList", mergeWithEmptyList},
   {"intersectFindsCommonItems", intersectFindsCommonItems},
   {"intersectWithNothingInCommon", intersectWithNothingInCommon},
   {"intersectIntoParameter", intersectIntoParameter},
};

int main(int argc, char* argv[]) {
   if (argc == 2 && strcmp(argv[1], "--list") == 0) {
      for (const Test& t : tests) cout << t.name << endl;
      return 0;
   }
   for (const Test& t : tests) {
      if (argc == 2 && strcmp(argv[1], t.name) != 0) continue;
      int before = failures;
      t.run();
      cout << (failures == before ? "PASS " : "FAIL ") << t.name << endl;
   }
   return failures == 0 ? 0 : 1;
}
