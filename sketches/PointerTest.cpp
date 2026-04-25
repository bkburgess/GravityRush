#include <iostream>
#include <string>

using std::string, std::cout;
struct Position {
    int x = 5;
    int y = 5;
};

class Agent {
private:
    Position pos;
    int id;
    int health;
public:
    Agent() {

    }
    void damage() {
        this->health -= 1;
    }
};

void changePosNoPointer(Position pos) {
    pos.x = 2;
    pos.y = 2;
}
void changePosWithPointer(Position *ppos) {
    ppos->x = 3;
    ppos->y = 3;
}

int main() {
    // TODO: what to test???
    // instantiate object, attempt to change with and without pointers
    Position pos;
    Position *ppos = &pos;
    cout << "Before changing";
    cout << pos.x << " " << pos.y << "\n";
    cout << ppos->x << " " << ppos->y << "\n";
    changePosNoPointer(pos);
    cout << "attempt change no pointer target is 2, 2: ";
    cout << pos.x << " " << pos.y << "\n";
    changePosWithPointer(ppos);
    cout << "attempt change with pointer target is 3, 3: ";
    cout << pos.x << " " <<pos.y << "\n";

    return 0;
}
