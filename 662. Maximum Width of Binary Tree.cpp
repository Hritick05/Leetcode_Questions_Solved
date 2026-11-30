class Solution {
public:
    int widthOfBinaryTree(TreeNode* root) {
        if (!root) return 0;

        unsigned long long maxWidth = 0;
        // Store {node, position index} for level-order traversal
        queue<pair<TreeNode*, unsigned long long>> q;
        q.push({root, 0});

        while (!q.empty()) {
            int levelSize = q.size();
            unsigned long long leftIdx = q.front().second;
            unsigned long long rightIdx = q.back().second;

            maxWidth = max(maxWidth, rightIdx - leftIdx + 1);

            for (int i = 0; i < levelSize; ++i) {
                auto [node, idx] = q.front();
                q.pop();

                // Normalize index to prevent overflow on deep trees
                unsigned long long normIdx = idx - leftIdx;

                if (node->left) {
                    q.push({node->left, 2 * normIdx});
                }
                if (node->right) {
                    q.push({node->right, 2 * normIdx + 1});
                }
            }
        }

        return static_cast<int>(maxWidth);
    }
};