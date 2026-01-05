// test_unordered_map.cpp
#include <bits/stdc++.h>
#include "student_unordered_map.h" // save your posted implementation in this file
using namespace std;

// Operation record for reproducibility
struct Op {
    string name;
    int key;
    int value; // used for assign
};

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // parse args
    long long num_ops = 1000000;
    unsigned int seed = (unsigned int)chrono::high_resolution_clock::now().time_since_epoch().count();
    if (argc >= 2) num_ops = atoll(argv[1]);
    if (argc >= 3) seed = (unsigned int)stoul(argv[2]);

    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> keyDist(0, 127);    // key space 0..127
    std::uniform_int_distribution<int> valDist(-1000000, 1000000);
    std::uniform_int_distribution<int> opDist(0, 99); // to pick op types

    // Containers under test
    student_std::unordered_map<int,int> smap;
    std::unordered_map<int,int> umap;

    vector<Op> history;
    history.reserve((size_t)min<long long>(num_ops, 1000000));

    auto check_invariants = [&](long long step)->bool {
        // 1) size() and empty()
        size_t s1 = smap.size();
        size_t s2 = umap.size();
        if (s1 != s2) {
            cerr << "Mismatch in size() at step " << step << " : student size=" << s1 << " std size=" << s2 << "\n";
            return false;
        }
        if (smap.empty() != umap.empty()) {
            cerr << "Mismatch in empty() at step " << step << "\n";
            return false;
        }
        /**
         * // 2) bucket_count() -- we check equality, but student's implementation might intentionally differ.
        try {
            size_t b1 = smap.bucket_count();
            size_t b2 = umap.bucket_count();
            if (b1 != b2) {
                // Do not treat this as fatal error necessarily, but report and continue.
                cerr << "Note: bucket_count differs at step " << step << " : student=" << b1 << " std=" << b2 << "\n";
                // (we don't return false here: many custom maps use different bucket counts)
            }
        } catch(...) {
            cerr << "student.bucket_count() threw an exception at step " << step << "\n";
            return false;
        }
         */

        // 3) Compare presence and values for all keys in key-space
        for (int k = 0; k <= 127; ++k) {
            bool s_contains = false;
            bool u_contains = (umap.find(k) != umap.end());
            try {
                s_contains = smap.contains(k);
            } catch(...) {
                cerr << "student.contains("<<k<<") threw at step " << step << "\n";
                return false;
            }
            if (s_contains != u_contains) {
                cerr << "Presence mismatch for key " << k << " at step " << step << " : student.contains=" << s_contains << " std.contains=" << u_contains << "\n";
                return false;
            }
            if (s_contains && u_contains) {
                // compare values
                int s_val = 0;
                int u_val = umap[k]; // safe because present
                try {
                    // caution: student's operator[] may create or return bad reference if incorrect.
                    // We attempt to use student.contains above to ensure key exists, then use operator[] to fetch value.
                    s_val = smap[k];
                } catch(...) {
                    cerr << "student.operator[] threw for existing key " << k << " at step " << step << "\n";
                    return false;
                }
                if (s_val != u_val) {
                    cerr << "Value mismatch for key " << k << " at step " << step << " : student=" << s_val << " std=" << u_val << "\n";
                    return false;
                }
            }
        }
        return true;
    };

    // initial quick check
    if (!check_invariants(0)) {
        cerr << "Initial invariants failed. Aborting.\n";
        return 2;
    }

    for (long long step = 1; step <= num_ops; ++step) {
        int opChoice = opDist(rng);
        int k = keyDist(rng);
        if (opChoice < 50) {
            // 50%: assign via operator[]
            int v = valDist(rng);
            history.push_back({"assign", k, v});
            try {
                smap[k] = v;
            } catch(...) {
                cerr << "student.operator[]= assignment threw at step " << step << "\n";
                goto REPORT;
            }
            umap[k] = v;
        } else if (opChoice < 70) {
            // 20%: erase
            history.push_back({"erase", k, 0});
            try {
                size_t sres = smap.erase(k);
                size_t ures = umap.erase(k);
                if ((sres > 0) != (ures > 0)) {
                    cerr << "Erase return mismatch at step " << step << " key=" << k << " student=" << sres << " std=" << ures << "\n";
                    goto REPORT;
                }
            } catch(...) {
                cerr << "student.erase threw at step " << step << "\n";
                goto REPORT;
            }
        } else if (opChoice < 85) {
            // 15%: contains check (no modification)
            history.push_back({"contains", k, 0});
            bool s_contains=false, u_contains=false;
            try { s_contains = smap.contains(k); } catch(...) { cerr << "student.contains threw at step " << step << "\n"; goto REPORT; }
            u_contains = (umap.find(k) != umap.end());
            if (s_contains != u_contains) {
                cerr << "Contains mismatch at step " << step << " key=" << k << " student=" << s_contains << " std=" << u_contains << "\n";
                goto REPORT;
            }
        } else {
            // 15%: clear
            history.push_back({"clear", -1, 0});
            try { smap.clear(); } catch(...) { cerr << "student.clear threw at step " << step << "\n"; goto REPORT; }
            umap.clear();
        }

        // after operation, verify full invariants
        if (!check_invariants(step)) {
REPORT:
            // print reproduction info and history
            cerr << "==== REPRODUCTION INFO ====\n";
            cerr << "Seed: " << seed << "\n";
            cerr << "Step failed: " << step << " of " << num_ops << "\n";
            cerr << "Last ~100 operations (most recent last):\n";
            int start = max<long long>(0, (long long)history.size() - 200);
            for (int i = start; i < (int)history.size(); ++i) {
                auto &op = history[i];
                if (op.name == "assign") cerr << i+1 << ": assign key=" << op.key << " val=" << op.value << "\n";
                else if (op.name == "erase") cerr << i+1 << ": erase key=" << op.key << "\n";
                else if (op.name == "contains") cerr << i+1 << ": contains key=" << op.key << "\n";
                else if (op.name == "clear") cerr << i+1 << ": clear\n";
            }
            cerr << "==== DUMP STD::UNORDERED_MAP CONTENT ====\n";
            for (auto &p : umap) {
                cerr << p.first << " -> " << p.second << "\n";
            }
            cerr << "==== DUMP STUDENT MAP (queried over key-space 0..127) ====\n";
            for (int k2 = 0; k2 <= 127; ++k2) {
                bool sc = false;
                try { sc = smap.contains(k2); } catch(...) { sc = false; }
                if (sc) {
                    int sv = 0;
                    try { sv = smap[k2]; } catch(...) { sv = 0; }
                    cerr << k2 << " -> " << sv << "\n";
                }
            }
            cerr << "==== END ====\n";
            return 1;
        }

        // keep history bounded
        if (history.size() > 1000000) history.erase(history.begin(), history.begin() + 500000);
    }

    cout << "All " << num_ops << " operations passed consistency checks (seed=" << seed << ").\n";
    return 0;
}
