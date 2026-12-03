#include <iostream>
#include <cassert>
#include "../src/package_bst.hpp"

using namespace std;

bool addPackage(PackageBST& bst, string id, string destination) {
    Package pkg = {id, destination};
    return bst.insert(pkg);
}

int main() {

    // Test 1: Empty tree
    {
        PackageBST bst;

        assert(bst.exists("P1") == false);
        assert(bst.remove("P1") == false);
        assert(bst.getDestination("P1") == "");

        cout << "Test 1 passed: Empty tree" << endl;
    }

    // Test 2: Insert, search and duplicate
    {
        PackageBST bst;

        assert(addPackage(bst, "P5", "C") == true);
        assert(addPackage(bst, "P3", "A") == true);
        assert(addPackage(bst, "P8", "D") == true);

        assert(addPackage(bst, "P3", "B") == false);
        assert(addPackage(bst, "", "A") == false);

        assert(bst.exists("P5") == true);
        assert(bst.exists("P9") == false);
        assert(bst.getDestination("P5") == "C");

        cout << "Test 2 passed: Insert and search" << endl;
    }

    // Test 3: Delete leaf node
    {
        PackageBST bst;

        addPackage(bst, "P5", "C");
        addPackage(bst, "P3", "A");
        addPackage(bst, "P8", "D");

        assert(bst.remove("P3") == true);
        assert(bst.exists("P3") == false);
        assert(bst.exists("P5") == true);

        cout << "Test 3 passed: Leaf deletion" << endl;
    }

    // Test 4: Delete node with one child
    {
        PackageBST bst;

        addPackage(bst, "P5", "C");
        addPackage(bst, "P3", "A");
        addPackage(bst, "P4", "B");

        assert(bst.remove("P3") == true);
        assert(bst.exists("P3") == false);
        assert(bst.exists("P4") == true);

        cout << "Test 4 passed: One child deletion" << endl;
    }

    // Test 5: Delete node with two children
    {
        PackageBST bst;

        addPackage(bst, "P5", "C");
        addPackage(bst, "P3", "A");
        addPackage(bst, "P8", "D");
        addPackage(bst, "P6", "B");
        addPackage(bst, "P9", "E");

        assert(bst.remove("P5") == true);
        assert(bst.exists("P5") == false);
        assert(bst.exists("P3") == true);
        assert(bst.exists("P6") == true);
        assert(bst.exists("P8") == true);
        assert(bst.exists("P9") == true);

        cout << "Test 5 passed: Two children deletion" << endl;
    }

    // Test 6: Delete only root
    {
        PackageBST bst;

        addPackage(bst, "P1", "A");

        assert(bst.remove("P1") == true);
        assert(bst.exists("P1") == false);
        assert(bst.remove("P1") == false);

        cout << "Test 6 passed: Root deletion" << endl;
    }

    cout << "All BST tests passed!" << endl;

    return 0;
}
