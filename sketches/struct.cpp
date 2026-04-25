#include <iostream>
#include <string>

using std::string;

struct _a {string c;}; // named struct with no instantiation
struct _b {string c;} B; // named struct with instantiation B
struct {string c;} C; //unnamed struct, with instantiation C
// struct {string c;}; // anonymous struct
// typedef struct _d {string c;}; // typedef needs a second argument
typedef struct _e {string c;} ee;
typedef struct {string c;} ff;
// typedef struct {string c;}; // typedef needs second argument

int main() {
    _a A;
    A.c = "A";

    _b BB;
    B.c = "B";
    BB.c = "BB";

    C.c = "C";

    //ee.c = "ee"; // Not valid
    ee E;
    E.c = "E";
    _e _E;
    _E.c = "_E";
    struct _e sE;
    sE.c = "sE";

    //ff.c = "ff"; // Not valid
    ff F;
    F.c = "F";

    std::cout << A.c << "\n";
    std::cout << B.c << " " << BB.c << "\n";
    std::cout << C.c << "\n";
    std::cout << /*ee.c << " " <<*/ E.c << " " << _E.c << " " << sE.c << "\n";
    std::cout << /*ff.c <<*/ F.c << " ";

    return 0;
}
