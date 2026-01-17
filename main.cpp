#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

bool contains(const vector<int>& frames, int page) {
    return find(frames.begin(), frames.end(), page) != frames.end();
}

int frameColumnWidth(int frameSize) {
    return frameSize * 4; // 4 chars per frame
}

void printFrameRow(const vector<int>& frames, int frameSize) {
    for (int i = 0; i < frameSize; i++) {
        if (i < frames.size())
            cout << setw(4) << frames[i];
        else
            cout << setw(4) << "-";
    }
}

void printHeader(int frameSize) {
    int fw = frameColumnWidth(frameSize);

    cout << "+------+";
    cout << string(fw, '-') << "+-------------+\n";
    cout << "| Page |";
    cout << setw(fw) << left << " Frames";
    cout << "| Page Fault |\n";
    cout << "+------+";
    cout << string(fw, '-') << "+-------------+\n";
    cout << right;
}

void printFooter(int frameSize) {
    int fw = frameColumnWidth(frameSize);
    cout << "+------+";
    cout << string(fw, '-') << "+-------------+\n";
}

int FIFO(const vector<int>& pages, int frameSize) {
    vector<int> frames;
    int faults = 0;

    cout << "\nFIFO Page Replacement\n";
    printHeader(frameSize);

    for (int page : pages) {
        bool fault = false;

        if (!contains(frames, page)) {
            if (frames.size() < frameSize)
                frames.push_back(page);
            else {
                frames.erase(frames.begin());
                frames.push_back(page);
            }
            faults++;
            fault = true;
        }

        cout << "| " << setw(4) << page << " |";
        printFrameRow(frames, frameSize);
        cout << "| " << setw(11) << (fault ? "Yes" : "No") << " |\n";
    }

    printFooter(frameSize);
    return faults;
}

int Optimal(const vector<int>& pages, int frameSize) {
    vector<int> frames;
    int faults = 0;

    cout << "\nOptimal Page Replacement\n";
    printHeader(frameSize);

    for (int i = 0; i < pages.size(); i++) {
        int page = pages[i];
        bool fault = false;

        if (!contains(frames, page)) {
            if (frames.size() < frameSize)
                frames.push_back(page);
            else {
                int index = -1, farthest = i + 1;

                for (int j = 0; j < frames.size(); j++) {
                    int k;
                    for (k = i + 1; k < pages.size(); k++)
                        if (frames[j] == pages[k])
                            break;

                    if (k == pages.size()) {
                        index = j;
                        break;
                    }
                    if (k > farthest) {
                        farthest = k;
                        index = j;
                    }
                }
                frames[index] = page;
            }
            faults++;
            fault = true;
        }

        cout << "| " << setw(4) << page << " |";
        printFrameRow(frames, frameSize);
        cout << "| " << setw(11) << (fault ? "Yes" : "No") << " |\n";
    }

    printFooter(frameSize);
    return faults;
}

int LRU(const vector<int>& pages, int frameSize) {
    vector<int> frames;
    vector<int> lruStack; 
    int faults = 0;

    cout << "\nLRU Page Replacement\n";
    printHeader(frameSize);

    for (int page : pages) {
        bool fault = false;

        if (!contains(frames, page)) {
            if (frames.size() < frameSize)
                frames.push_back(page);
            else {
                int victim = lruStack.back();
                auto it = find(frames.begin(), frames.end(), victim);
                *it = page;
                lruStack.pop_back();
            }
            faults++;
            fault = true;
        } else {
            lruStack.erase(find(lruStack.begin(), lruStack.end(), page));
        }

        lruStack.insert(lruStack.begin(), page);

        cout << "| " << setw(4) << page << " |";
        printFrameRow(frames, frameSize);
        cout << "| " << setw(11) << (fault ? "Yes" : "No") << " |\n";

        cout << "   LRU Stack (MRU->LRU): ";
        for (int p : lruStack)
            cout << p << " ";
        cout << endl;
    }

    printFooter(frameSize);
    return faults;
}

int main() {
    int n, frameSize;

    cout << "Enter number of pages: ";
    cin >> n;

    vector<int> pages(n);
    cout << "Enter page reference string:\n";
    for (int i = 0; i < n; i++)
        cin >> pages[i];

    cout << "Enter frame size: ";
    cin >> frameSize;

    int fifo = FIFO(pages, frameSize);
    int optimal = Optimal(pages, frameSize);
    int lru = LRU(pages, frameSize);

    cout << "\nFinal Comparison\n";
    cout << "----------------\n";
    cout << "FIFO Page Faults    : " << fifo << endl;
    cout << "Optimal Page Faults : " << optimal << endl;
    cout << "LRU Page Faults     : " << lru << endl;

    return 0;
}
