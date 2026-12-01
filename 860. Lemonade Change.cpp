class Solution {
public:
    bool lemonadeChange(vector<int>& bills) {
        int five = 0; // Count of $5 bills
        int ten = 0;  // Count of $10 bills

        for (int bill : bills) {
            if (bill == 5) {
                // No change needed; just keep the $5 bill
                five++;
            } 
            else if (bill == 10) {
                // Need to give $5 change
                if (five == 0) {
                    return false; // Cannot make change
                }
                five--;
                ten++;
            } 
            else { // bill == 20
                // Need to give $15 change
                // Greedy choice: prioritize giving one $10 + one $5 to save $5 bills
                if (ten > 0 && five > 0) {
                    ten--;
                    five--;
                } 
                // Fallback: give three $5 bills
                else if (five >= 3) {
                    five -= 3;
                } 
                else {
                    return false; // Cannot make $15 change
                }
            }
        }

        return true; // All customers received exact change
    }
};