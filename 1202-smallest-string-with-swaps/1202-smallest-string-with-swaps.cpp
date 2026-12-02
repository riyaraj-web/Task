class Solution {
public:
    vector<int> parent;
    vector<int> rank;

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);  // path compression
        }
        return parent[x];
    }

    void Union(int x, int y) {
        int px = find(x);
        int py = find(y);
        if (px == py) return;

        // union by rank: attach the shorter tree under the taller one
        if (rank[px] < rank[py]) swap(px, py);
        parent[py] = px;
        if (rank[px] == rank[py]) rank[px]++;
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();

        parent.resize(n);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        rank.assign(n, 0);

        for (auto& p : pairs) {
            Union(p[0], p[1]);
        }

        // group indices by their connected component
        unordered_map<int, vector<int>> mp;
        for (int i = 0; i < n; i++) {
            mp[find(i)].push_back(i);
        }

        // within each component, sort the characters and place them in index order
        for (auto& [root, indices] : mp) {
            string chars;
            for (int idx : indices) {
                chars += s[idx];
            }
            sort(chars.begin(), chars.end());

            for (int k = 0; k < indices.size(); k++) {
                s[indices[k]] = chars[k];
            }
        }
        return s;
    }
};