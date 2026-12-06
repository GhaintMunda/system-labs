#include <iostream>    // for cout
#include <unistd.h>    // for fork() and getpid()
using namespace std;
#include <sys/wait.h>

int main() {
    cout << "hello, I am " << getpid() << endl;   // getpid() = my process id

    int rc = fork();   // from here on, TWO processes run this code

    if (rc < 0) {
        cout << "fork failed" << endl;
    } else if (rc == 0) {
        // only the CHILD gets 0
        char *args[] = {(char*)"ls", (char*)"-l", nullptr};
          execvp(args[0], args);
          cout << "this should not print" << endl;
    } else {
        // only the PARENT gets the child's id
        wait(NULL);
        cout << "I am the parent of " << rc << ", my pid " << getpid() << endl;
    }
    return 0;
}