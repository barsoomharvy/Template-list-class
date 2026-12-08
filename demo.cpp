// Demonstrates the List<T> template with two different item types:
// NodeData (number + letter) and Employee (read from data files).
// Build and run with:  make run

#include <iostream>

#include "employee.h"
#include "list.h"
#include "nodedata.h"

using namespace std;

static void heading(const string& title) {
   cout << endl << "== " << title << " ==" << endl;
}

int main() {
   // ---- List<NodeData>: sorted by number, then letter ----
   List<NodeData> numbers1, numbers2, common;
   numbers1.insert(new NodeData(20, 'n'));
   numbers1.insert(new NodeData(10, 'f'));
   numbers1.insert(new NodeData(16, 'u'));
   numbers1.insert(new NodeData(25, '!'));

   numbers2.insert(new NodeData(16, 'u'));
   numbers2.insert(new NodeData(15, 't'));
   numbers2.insert(new NodeData(25, '!'));
   numbers2.insert(new NodeData(14, 's'));

   heading("numbers1 (inserted out of order, stored sorted)");
   cout << numbers1;
   heading("numbers2");
   cout << numbers2;
   common.intersect(numbers1, numbers2);
   heading("intersect(numbers1, numbers2)");
   cout << common;

   // ---- List<Employee>: sorted by last name, then first name ----
   const char* fileA = "data/team-a.txt";
   const char* fileB = "data/team-b.txt";
   ifstream inA(fileA), inB(fileB);
   if (!inA || !inB) {
      cerr << "Could not open " << (!inA ? fileA : fileB)
           << " (run from the repository folder)" << endl;
      return 1;
   }

   List<Employee> teamA, teamB, both, everyone;
   teamA.buildList(inA);
   teamB.buildList(inB);

   heading("Team A (from data/team-a.txt)");
   cout << teamA;
   heading("Team B (from data/team-b.txt)");
   cout << teamB;

   both.intersect(teamA, teamB);
   heading("On both teams: intersect(teamA, teamB)");
   cout << both;

   Employee* found = NULL;
   Employee target("George", "Hayward");  // last name, first name (file order)
   heading("retrieve George Hayward from Team A");
   if (teamA.retrieve(target, found)) cout << "Found: " << *found;
   else cout << "Not found" << endl;

   Employee* removed = NULL;
   heading("remove George Hayward from Team B");
   if (teamB.remove(target, removed)) {
      cout << "Removed: " << *removed;
      delete removed;  // remove() hands ownership of the item to the caller
   }

   everyone.merge(teamA, teamB);
   heading("merge(teamA, teamB): one sorted list, inputs left empty");
   cout << everyone;
   cout << "teamA is " << (teamA.isEmpty() ? "empty" : "not empty") << ", "
        << "teamB is " << (teamB.isEmpty() ? "empty" : "not empty") << endl;

   List<Employee> copy(everyone);
   heading("copy constructor makes an independent deep copy");
   cout << "copy " << (copy == everyone ? "equals" : "does not equal")
        << " the original" << endl;
   everyone.makeEmpty();
   cout << "after emptying the original, the copy still has "
        << (copy.isEmpty() ? "nothing" : "all its items") << endl;

   return 0;
}
