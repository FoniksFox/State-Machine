#ifndef FSM_HPP
#define FSM_HPP

#include <concepts>
#include <tuple>
#include <type_traits>
#include <cstddef>
#include <array>

namespace fsm {

    /**
     * @brief Concept that checks if a type T has a static update function pointer.
     * 
     * A State must have:
     * - 'update' - a static constexpr pointer to a function returning void
     * 
     * Example:
     * 
     * ```cpp
     * struct MyState {
     *     static void (*update)() = []() { std::cout << "Updating MyState" << std::endl; };
     * };
     * ```
     */
    template <typename T>
    concept State = requires {
        T::update;
        requires std::is_convertible_v<decltype(T::update), void(*)()>;
        requires requires { typename std::integral_constant<void(*)(), T::update>; };
    };

    /**
     * @brief Concept that checks if a type T has the required members to be a Transition.
     * 
     * A Transition must have:
     * 
     * - 'from' - a type alias to a State type
     * 
     * - 'to' - a type alias to a State type
     * 
     * - 'guard' - a static constexpr pointer to a function returning bool
     * 
     * - 'action' - a static constexpr pointer to a function returning void
     * 
     * Example:
     * ```cpp
     * struct MyTransition {
     *    using from = StateA;
     *    using to = StateB;
     *    static constexpr bool (*guard)() = []() { return true; };
     *    static constexpr void (*action)() = []() { std::cout << "Transitioning from A to B" << std::endl; };
     * };
     * ```
     */
    template <typename T>
    concept Transition = requires {
        typename T::from;
        typename T::to;
        requires State<typename T::from>;
        requires State<typename T::to>;
    
        T::guard;
        requires std::is_convertible_v<decltype(T::guard), bool(*)()>;
        requires requires { typename std::integral_constant<bool(*)(), T::guard>; };
        T::action;
        requires std::is_convertible_v<decltype(T::action), void(*)()>;
        requires requires { typename std::integral_constant<void(*)(), T::action>; };
    };

    /**
     * @brief A compile-time list of States.
     * 
     * Provides utilities to get the size of the list and to find the index of a specific State type.
     * 
     * @tparam States Variadic template parameter pack of State types.
     * 
     * @sa State
     */
    template <State... States>
    struct StateList {
        using Tuple = std::tuple<States...>;

        static constexpr std::size_t size = sizeof...(States);

        /**
         * @brief Get the index of a specific State type S in the StateList.
         * 
         * @tparam S The State type to find.
         * 
         * @return The index of the State type S. If S is not found, a static assertion will fail.
         * 
         * @note This function performs a compile-time search and will result in a compilation error if the state is not found.
         */
        template <State S>
        static constexpr std::size_t id() {
            constexpr std::size_t index = []<std::size_t... I>(std::index_sequence<I...>) -> std::size_t {
                std::size_t result = static_cast<std::size_t>(-1);
                ((std::is_same_v<S, std::tuple_element_t<I, Tuple>> ? (result = I, true) : false) || ...);
                return result;
            }(std::index_sequence_for<States...>{});
            
            static_assert(index != static_cast<std::size_t>(-1), "State not found in StateList");
            return index;
        }
    };

    /**
     * @brief A compile-time list of Transitions.
     * 
     * Provides utilities to get the size of the list and to filter transitions based on their 'from' state.
     * 
     * @tparam Transitions Variadic template parameter pack of Transition types.
     * 
     * @sa Transition
     */
    template <Transition... Transitions>
    struct TransitionList {
        using Tuple = std::tuple<Transitions...>;
        
        static constexpr std::size_t size = sizeof...(Transitions);
        
        /**
         * @brief Get all transitions originating from a specific state type.
         * 
         * @tparam FromState The State type from which transitions originate.
         */
        template <typename FromState>
        static constexpr auto outgoing() {
            return filter<FromState>();
        }
        
    private:
        template <typename From>
        static constexpr auto filter() {
            return []<std::size_t... I>(std::index_sequence<I...>) {
                return std::tuple_cat(
                    std::conditional_t<
                        std::is_same_v<From, typename std::tuple_element_t<I, Tuple>::from>,
                        std::tuple<std::tuple_element_t<I, Tuple>>,
                        std::tuple<>
                    >{}...
                );
            }(std::make_index_sequence<size>{});
        }
    };

    /**
     * @brief A compile-time representation of the state transition table.
     * 
     * Maps each state to its possible outgoing transitions via a tuple of tuples.
     * 
     * @tparam States The list of states.
     * @tparam Transitions The list of transitions.
     * 
     * Example:
     * ```cpp
     * using MyStates = StateList<StateA, StateB, StateC>;
     * using MyTransitions = TransitionList<Transition1, Transition2, Transition3>;
     * using MyTransitionTable = TransitionTable<MyStates, MyTransitions>;
     * 
     * // Access outgoing transitions for StateA
     * using StateATransitions = std::tuple_element_t<0, MyTransitionTable::type>;
     * using StateATransitions2 = MyTransitionTable::template outgoing_at<0>();
     * using StateATransitions3 = MyTransitionTable::template outgoing<StateA>();
     * ```
     * 
     * @sa StateList
     * @sa TransitionList
     */
    template <typename States, typename Transitions>
    struct TransitionTable;
    
    template <State... States, Transition... Transitions>
    struct TransitionTable<StateList<States...>, TransitionList<Transitions...>> {

        // (TODO) Add static_assert to ensure all 'from' and 'to' states in Transitions are in States
        // (TODO) Add static_assert to ensure no duplicate transitions exist
        // (TODO) Add static_assert to ensure no state is isolated (i.e., every state has at least one incoming or outgoing transition)
        // (TODO) Add static_assert to ensure there are no unreachable states from any state (i.e., the FSM is fully connected)

        using type = std::tuple<
            decltype(TransitionList<Transitions...>::template outgoing<States>())...
        >;
        
        /**
         * @brief Get all outgoing transitions from a specific state type.
         * 
         * @tparam FromState The State type from which to get outgoing transitions.
         * @return A tuple containing all transitions originating from FromState.
         */
        template <State FromState>
        static constexpr auto outgoing() {
            return TransitionList<Transitions...>::template outgoing<FromState>();
        }
        
        /**
         * @brief Get all outgoing transitions from a state at a specific index.
         * 
         * @tparam Index The index of the state in the StateList.
         * @return A tuple containing all transitions originating from the state at Index.
         */
        template <std::size_t Index>
        static constexpr auto outgoing_at() {
            return std::get<Index>(type{});
        }
    };
    
    /**
     * @brief Finite State Machine (FSM) class template.
     * @tparam States A StateList containing all possible states.
     * @tparam Transitions A TransitionList containing all possible transitions.
     * 
     * Example:
     * ```cpp
     * using MyStates = StateList<StateA, StateB, StateC>;
     * using MyTransitions = TransitionList<Transition1, Transition2, Transition3>;
     * using MyFSM = FSM<MyStates, MyTransitions>;
     * MyFSM fsm; // Initializes to the first state (StateA)
     * 
     * fsm.update(); // Calls the update function of the current state
     * fsm.check_transitions(); // Checks and performs transitions based on the current state and guards
     * ```
     * 
     * @sa StateList
     * @sa TransitionList
     * @sa TransitionTable
     */
    template <typename States, typename Transitions>
    class FSM {
        using TransitionTableType = TransitionTable<States, Transitions>;
        std::size_t current_state_index = 0;

        /**
         * @brief Check transitions for a specific state index and perform actions if guards are true.
         * @tparam StateIndex The index of the state to check transitions for.
         */
        template <std::size_t StateIndex>
        void check_transitions_for_state() {
            using CurrentState = std::tuple_element_t<StateIndex, typename States::Tuple>;
            auto transitions = TransitionTableType::template outgoing<CurrentState>();
            
            std::apply([this](auto... transition) {
                (void)((decltype(transition)::guard() ? (decltype(transition)::action(), 
                    current_state_index = States::template id<typename decltype(transition)::to>(), true) 
                    : false) || ...);
            }, transitions);
        }
        
        static constexpr auto update_functions = []<std::size_t... I>(std::index_sequence<I...>) {
            return std::array<void(*)(), States::size>{
                std::tuple_element_t<I, typename States::Tuple>::update...
            };
        }(std::make_index_sequence<States::size>{});
        
        static constexpr auto transition_guards = []<std::size_t... I>(std::index_sequence<I...>) {
            return std::array<void(FSM::*)(), States::size>{
                &FSM::check_transitions_for_state<I>...
            };
        }(std::make_index_sequence<States::size>{});

    public:
        /**
         * @brief Default constructor initializes the FSM to the first state (index 0).
         */
        FSM() = default;

        /**
         * @brief Constructor that initializes the FSM to a specific initial state by index.
         * @note The initial_state_index must be within the bounds of the States list. A static assertion will fail if it is not.
         */
        FSM(std::size_t initial_state_index) : current_state_index(initial_state_index) {
            static_assert(initial_state_index < States::size, "Initial state index out of bounds");
        }

        /**
         * @brief Call the update function of the current state.
         */
        void update() {
            update_functions[current_state_index]();
        }

        /**
         * @brief Check and perform transitions based on the current state and guard conditions.
         */
        void check_transitions() {
            (this->*transition_guards[current_state_index])();
        }
    };

    // (TODO) Add helper functions to create the fsm from a more user-friendly syntax
}


#endif // FSM_HPP