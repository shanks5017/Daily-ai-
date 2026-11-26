#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool stoneGame(int n) {
        if (n < 10) return false;
        int remaining = n - 10;
        int required = 9; // Bob's turn
        bool isBobTurn = true;
        while (true) {
            if (remaining < required) {
                // current player cannot move, other wins
                return !isBobTurn; // Alice wins if it's Bob's turn now
            }
            remaining -= required;
            required--;
            isBobTurn = !isBobTurn;
            if (required <= 0) {
                // No further moves needed, game ends, last mover wins
                return !isBobTurn; // the player who just moved wins
            }
        }
    }
};