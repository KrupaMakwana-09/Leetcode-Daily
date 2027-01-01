class NumArray {
public:

    vector<int> seg;
    int n;

    // Build Segment Tree
    void segTree(int index, int l, int r, vector<int>& nums) {

        if (l == r) {
            seg[index] = nums[l];
            return;
        }

        int mid = l + (r - l) / 2;

        segTree(2 * index + 1, l, mid, nums);
        segTree(2 * index + 2, mid + 1, r, nums);

        seg[index] = seg[2 * index + 1] + seg[2 * index + 2];
    }

    // Constructor
    NumArray(vector<int>& nums) {

        n = nums.size();

        seg.resize(4 * n);

        if (n > 0) {
            segTree(0, 0, n - 1, nums);
        }
    }

    // Recursive Update
    void update(int i, int val, int index, int l, int r) {

        if (l == r) {
            seg[index] = val;
            return;
        }

        int mid = l + (r - l) / 2;

        if (i > mid) {
            update(i, val, 2 * index + 2, mid + 1, r);
        }
        else {
            update(i, val, 2 * index + 1, l, mid);
        }

        seg[index] = seg[2 * index + 1] + seg[2 * index + 2];
    }

    // Public Update Function
    void update(int index, int val) {

        if (n > 0) {
            update(index, val, 0, 0, n - 1);
        }
    }

    // Recursive Range Sum Query
    int sumRange(int start, int end, int index, int l, int r) {

        // No overlap
        if (end < l || start > r) {
            return 0;
        }

        // Complete overlap
        if (start <= l && r <= end) {
            return seg[index];
        }

        // Partial overlap
        int mid = l + (r - l) / 2;

        return sumRange(start, end, 2 * index + 1, l, mid)
             + sumRange(start, end, 2 * index + 2, mid + 1, r);
    }

    // Public Range Sum Function
    int sumRange(int left, int right) {

        if (n == 0) return 0;

        return sumRange(left, right, 0, 0, n - 1);
    }
};