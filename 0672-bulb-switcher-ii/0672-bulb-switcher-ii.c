int flipLights(int n, int presses) {
    // 0 presses leaves all bulbs in their single initial state
    if (presses == 0) return 1;
    
    // For n = 1, the bulb can only be ON or OFF
    if (n == 1) return 2;
    
    // For n = 2, 1 press yields 3 states; 2+ presses yield all 4 states
    if (n == 2) {
        return (presses == 1) ? 3 : 4;
    }
    
    // For n >= 3, the first 3 bulbs uniquely determine the rest of the pattern
    if (presses == 1) return 4;
    if (presses == 2) return 7;
    return 8;
}
