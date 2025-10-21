#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Node {
    pair<int, int> root;
    vector<pair<int, int>> pointsSortedByY;
    Node* left;
    Node* right;
    Node* auxTree;

    Node(pair<int, int> pt) : root(pt), left(nullptr), right(nullptr), auxTree(nullptr) {
        pointsSortedByY.push_back(pt);
    }
};

vector<pair<int, int>> mergeByY(const vector<pair<int, int>>& left, const vector<pair<int, int>>& right) {
    vector<pair<int, int>> merged;
    int i = 0, j = 0;
    while (i < left.size() && j < right.size()) {
        if (left[i].second < right[j].second)
            merged.push_back(left[i++]);
        else
            merged.push_back(right[j++]);
    }
    while (i < left.size()) merged.push_back(left[i++]);
    while (j < right.size()) merged.push_back(right[j++]);
    return merged;
}

Node* buildYTree(const vector<pair<int, int>>& pointsSortedByY) {
    if (pointsSortedByY.empty()) return nullptr;
    int mid = pointsSortedByY.size() / 2;
    Node* root = new Node(pointsSortedByY[mid]);

    vector<pair<int, int>> left(pointsSortedByY.begin(), pointsSortedByY.begin() + mid);
    vector<pair<int, int>> right(pointsSortedByY.begin() + mid + 1, pointsSortedByY.end());

    root->left = buildYTree(left);
    root->right = buildYTree(right);
    return root;
}

Node* buildXTree(vector<pair<int, int>>& pointsSortedByX) {
    if (pointsSortedByX.empty()) return nullptr;
    int mid = (pointsSortedByX.size() - 1) / 2;
    Node* root = new Node(pointsSortedByX[mid]);

    vector<pair<int, int>> left(pointsSortedByX.begin(), pointsSortedByX.begin() + mid);
    vector<pair<int, int>> right(pointsSortedByX.begin() + mid + 1, pointsSortedByX.end());

    root->left = buildXTree(left);
    root->right = buildXTree(right);

    vector<pair<int, int>> mergedY;
    if (root->left) mergedY = root->left->pointsSortedByY;
    if (root->right) mergedY = mergeByY(mergedY, root->right->pointsSortedByY);
    mergedY.push_back(root->root);
    sort(mergedY.begin(), mergedY.end(), [](auto& a, auto& b) {
        return a.second < b.second;
    });
    root->pointsSortedByY = mergedY;

    root->auxTree = buildYTree(root->pointsSortedByY);
    return root;
}

void searchYTree(Node* node, int yMin, int yMax, vector<pair<int, int>>& result) {
    if (!node) return;
    if (yMin <= node->root.second && node->root.second <= yMax)
        result.push_back(node->root);
    if (node->left && yMin <= node->root.second)
        searchYTree(node->left, yMin, yMax, result);
    if (node->right && node->root.second <= yMax)
        searchYTree(node->right, yMin, yMax, result);
}

void searchXTree(Node* node, int xMin, int xMax, int yMin, int yMax, vector<pair<int, int>>& result) {
    if (!node) return;
    if (node->root.first < xMin) {
        searchXTree(node->right, xMin, xMax, yMin, yMax, result);
    }
    else if (node->root.first > xMax) {
        searchXTree(node->left, xMin, xMax, yMin, yMax, result);
    }
    else {
        if (yMin <= node->root.second && node->root.second <= yMax)
            result.push_back(node->root);
        if (node->left) {
            if (xMin <= node->left->root.first) {
                searchYTree(node->left->auxTree, yMin, yMax, result);
            } else {
                searchXTree(node->left, xMin, xMax, yMin, yMax, result);
            }
        }
        if (node->right) {
            if (node->right->root.first <= xMax) {
                searchYTree(node->right->auxTree, yMin, yMax, result);
            } else {
                searchXTree(node->right, xMin, xMax, yMin, yMax, result);
            }
        }
    }
}

class PointDatabase {
    Node* root;
public:
    PointDatabase(vector<pair<int, int>>& points) {
        sort(points.begin(), points.end());
        root = buildXTree(points);
    }

    vector<pair<int, int>> searchNearby(pair<int, int> q, int d) {
        vector<pair<int, int>> result;
        int xMin = q.first - d;
        int xMax = q.first + d;
        int yMin = q.second - d;
        int yMax = q.second + d;
        searchXTree(root, xMin, xMax, yMin, yMax, result);
        return result;
    }
};

int main() {
    vector<pair<int, int>> points = {{38, 26}, {43, 24}, {5, 25}, {30, 2}, {29, 7}, {37, 16},
                                     {51, 15}, {40, 23}, {23, 20}, {8, 49}, {34, 45}, {42, 12},
                                     {32, 39}, {17, 19}, {12, 4}};

    PointDatabase db(points);
    vector<pair<int, int>> result = db.searchNearby({20, 40}, 20);

    cout << "near by point -->  " << endl ;

    for (auto& pt : result)
        cout << "(" << pt.first << ", " << pt.second << ")\n";

    return 0;
}