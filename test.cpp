#include "fsm.hpp"
#include <iostream>

struct StateA {
    static constexpr void (*update)() = []() {
        std::cout << "Updating State A" << std::endl;
    };
};

struct StateB {
    static constexpr void (*update)() = []() {
        std::cout << "Updating State B" << std::endl;
    };
};

struct StateC {
    static constexpr void (*update)() = []() {
        std::cout << "Updating State C" << std::endl;
    };
};

struct Transition1 {
    using from = StateA;
    using to = StateB;
    static constexpr bool (*guard)() = []() {
        std::cout << "Guard for Transition 1 (A -> B) checked." << std::endl;
        return true; // Always true for testing
    };
    static constexpr void (*action)() = []() {
        std::cout << "Action for Transition 1 (A -> B) executed." << std::endl;
    };
};

struct Transition2 {
    using from = StateB;
    using to = StateC;
    static constexpr bool (*guard)() = []() {
        std::cout << "Guard for Transition 2 (B -> C) checked." << std::endl;
        return true; // Always true for testing
    };
    static constexpr void (*action)() = []() {
        std::cout << "Action for Transition 2 (B -> C) executed." << std::endl;
    };
};

fsm::FSM<
    fsm::StateList<StateA, StateB, StateC>,
    fsm::TransitionList<Transition1, Transition2>
> myFSM;


int main() {
    for (int i = 0; i < 5; ++i) {
        std::cout << "Cycle " << i + 1 << ":" << std::endl;
        myFSM.update();
        myFSM.check_transitions();
        std::cout << "------------------------" << std::endl;
    }
    return 0;
}