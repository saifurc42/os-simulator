#include <iostream>
#include <vector>
#include <numeric>
#include <queue>
#include <algorithm>
#include <set>
#include <list>
#include <map>
#include <iomanip>
#include <sstream>
#include <limits>

// Conditional compilation to clear the console
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// ==============================================================================
// DeadlockDetector Class for Banker's Algorithm
// ==============================================================================
/**
 * @class DeadlockDetector
 * @brief Contains algorithms for detecting deadlocks based on a custom algorithm.
 */
class DeadlockDetector {
public:
    /**
     * @brief Implements a custom deadlock detection algorithm based on resource availability.
     * @param currentAllocation A matrix representing current resource allocations.
     * @param maxDemand A matrix representing the maximum demand of each process.
     * @param availableResources A vector of available resource instances.
     * @return true if the system is in a safe state, false otherwise.
     */
    bool detectDeadlock(const std::vector<std::vector<int>>& currentAllocation,
                const std::vector<std::vector<int>>& maxDemand,
                const std::vector<int>& availableResources) {
        int numProcesses = currentAllocation.size();
        if (numProcesses == 0) {
            std::cout << "No processes to check. No deadlock detected." << std::endl;
            return false;
        }
        int numResources = availableResources.size();

        std::vector<int> work = availableResources;
        std::vector<bool> finish(numProcesses, false);

        // Calculate the 'need' matrix (which the user refers to as 'requesting')
        std::vector<std::vector<int>> need(numProcesses, std::vector<int>(numResources));
        for (int i = 0; i < numProcesses; ++i) {
            for (int j = 0; j < numResources; ++j) {
                need[i][j] = maxDemand[i][j] - currentAllocation[i][j];
            }
        }

        int count = 0;
        std::vector<int> safeSequence;
        while (count < numProcesses) {
            bool found = false;
            for (int p = 0; p < numProcesses; ++p) {
                if (!finish[p]) {
                    bool canFinish = true;
                    // Check if process is requesting resources
                    for (int r = 0; r < numResources; ++r) {
                        if (need[p][r] > work[r]) {
                            canFinish = false;
                            break;
                        }
                    }
                    if (canFinish) {
                        for (int r = 0; r < numResources; ++r) {
                            work[r] += currentAllocation[p][r];
                        }
                        finish[p] = true;
                        safeSequence.push_back(p);
                        found = true;
                        count++;
                    }
                }
            }
            if (!found) {
                std::cout << "Deadlock Detected." << std::endl;
                return true;
            }
        }
        
        std::cout << "No Deadlock Detected." << std::endl;
        std::cout << "Safe Sequence: ";
        for (int p : safeSequence) {
            std::cout << "P" << p << " ";
        }
        std::cout << std::endl;
        return false;
    }
};

// ==============================================================================
// PageManager Class for Paging Simulation
// ==============================================================================
/**
 * @class PageManager
 * @brief Simulates a paging system using various algorithms.
 */
class PageManager {
private:
    void printTable(const std::vector<int>& pageReferences, const std::vector<std::vector<int>>& framesAtStep, const std::vector<char>& status, int frameCount) {
        std::cout << std::string(15 + (pageReferences.size() * 5) + 1, '-') << std::endl;
        std::cout << std::left << std::setw(15) << "Page References" << " |";
        for(int page : pageReferences){
            std::cout << std::setw(4) << page << "|";
        }
        std::cout << std::endl;
        std::cout << std::string(15 + (pageReferences.size() * 5) + 1, '-') << std::endl;
        
        for(int i = 0; i < frameCount; ++i){
            std::cout << std::left << std::setw(15) << "Frame " + std::to_string(i) << " |";
            for(size_t j = 0; j < pageReferences.size(); ++j){
                if(i < framesAtStep[j].size()){
                    std::cout << std::setw(4) << framesAtStep[j][i] << "|";
                } else {
                    std::cout << std::setw(4) << "-" << "|";
                }
            }
            std::cout << std::endl;
        }
        std::cout << std::string(15 + (pageReferences.size() * 5) + 1, '-') << std::endl;
        std::cout << std::left << std::setw(15) << "Status" << " |";
        for(const auto& s : status){
            std::cout << std::setw(4) << s << "|";
        }
        std::cout << std::endl;
        std::cout << std::string(15 + (pageReferences.size() * 5) + 1, '-') << std::endl;
    }
    
public:
    /**
     * @brief Simulates a series of page references using the FIFO algorithm.
     * @param pageReferences A vector of integers representing the page request sequence.
     * @param frameCount The total number of available frames in memory.
     */
    void simulateFIFO(const std::vector<int>& pageReferences, int frameCount = 3) {
        std::cout << "\n--- FIFO Page Replacement Simulation ---" << std::endl;
        std::vector<int> frames(frameCount, -1);
        std::vector<std::vector<int>> framesHistory(pageReferences.size(), std::vector<int>(frameCount, -1));
        std::vector<char> status(pageReferences.size());
        std::queue<int> frameQueue;
        
        int pageFaults = 0;
        int pageHits = 0;
        int nextFrame = 0;

        for (size_t i = 0; i < pageReferences.size(); ++i) {
            int page = pageReferences[i];
            bool pageFound = false;

            // Check for page hit
            for (int f : frames) {
                if (f == page) {
                    pageFound = true;
                    break;
                }
            }
            
            if (pageFound) {
                pageHits++;
                status[i] = 'H';
            } else {
                pageFaults++;
                status[i] = 'F';

                // Check for empty frame
                if (frameQueue.size() < frameCount) {
                    frames[nextFrame++] = page;
                    frameQueue.push(page);
                } else {
                    int oldestPage = frameQueue.front();
                    frameQueue.pop();

                    for (int j = 0; j < frameCount; ++j) {
                        if (frames[j] == oldestPage) {
                            frames[j] = page;
                            break;
                        }
                    }
                    frameQueue.push(page);
                }
            }
            framesHistory[i] = frames;
        }

        printTable(pageReferences, framesHistory, status, frameCount);
        std::cout << "Total Page Hits: " << pageHits << std::endl;
        std::cout << "Total Page Faults: " << pageFaults << std::endl;
    }

    /**
     * @brief Simulates a series of page references using the LRU algorithm.
     * @param pageReferences A vector of integers representing the page request sequence.
     * @param frameCount The total number of available frames in memory.
     */
    void simulateLRU(const std::vector<int>& pageReferences, int frameCount = 4) {
        std::cout << "\n--- LRU Page Replacement Simulation ---" << std::endl;
        std::vector<int> frames;
        std::vector<std::vector<int>> framesHistory(pageReferences.size());
        std::vector<char> status(pageReferences.size());
        std::list<int> lruList; // Tracks usage order
        std::map<int, std::list<int>::iterator> lruMap; // Fast lookup
        
        int pageFaults = 0;
        int pageHits = 0;

        for (size_t i = 0; i < pageReferences.size(); ++i) {
            int page = pageReferences[i];
            
            if (lruMap.find(page) == lruMap.end()) {
                pageFaults++;
                status[i] = 'F';

                if (frames.size() < frameCount) {
                    frames.push_back(page);
                    lruList.push_front(page);
                    lruMap[page] = lruList.begin();
                } else {
                    int lruPage = lruList.back();
                    lruList.pop_back();
                    lruMap.erase(lruPage);
                    
                    // Replace in frames vector
                    for(size_t j = 0; j < frames.size(); ++j){
                        if(frames[j] == lruPage){
                            frames[j] = page;
                            break;
                        }
                    }

                    lruList.push_front(page);
                    lruMap[page] = lruList.begin();
                }
            } else {
                pageHits++;
                status[i] = 'H';
                lruList.erase(lruMap[page]);
                lruList.push_front(page);
                lruMap[page] = lruList.begin();
            }

            // Create a snapshot for history
            std::vector<int> currentFrames = frames;
            framesHistory[i] = currentFrames;
        }
        
        printTable(pageReferences, framesHistory, status, frameCount);
        std::cout << "Total Page Hits: " << pageHits << std::endl;
        std::cout << "Total Page Faults: " << pageFaults << std::endl;
    }

    /**
     * @brief Simulates a series of page references using the Optimal algorithm.
     * @param pageReferences A vector of integers representing the page request sequence.
     * @param frameCount The total number of available frames in memory.
     */
    void simulateOptimal(const std::vector<int>& pageReferences, int frameCount = 4) {
        std::cout << "\n--- Optimal Page Replacement Simulation ---" << std::endl;
        std::vector<int> frames;
        std::vector<std::vector<int>> framesHistory(pageReferences.size());
        std::vector<char> status(pageReferences.size());
        
        int pageFaults = 0;
        int pageHits = 0;

        for (size_t i = 0; i < pageReferences.size(); ++i) {
            int page = pageReferences[i];
            bool pageFound = false;

            // Check for page hit
            for (int f : frames) {
                if (f == page) {
                    pageFound = true;
                    break;
                }
            }

            if (pageFound) {
                pageHits++;
                status[i] = 'H';
            } else {
                pageFaults++;
                status[i] = 'F';
                
                if (frames.size() < frameCount) {
                    frames.push_back(page);
                } else {
                    int pageToReplace = -1;
                    int farthestDistance = -1;
                    
                    for (int framePage : frames) {
                        size_t j;
                        for (j = i + 1; j < pageReferences.size(); ++j) {
                            if (pageReferences[j] == framePage) {
                                break;
                            }
                        }
                        if (j == pageReferences.size()) {
                            pageToReplace = framePage;
                            break;
                        } else if (j > farthestDistance) {
                            farthestDistance = j;
                            pageToReplace = framePage;
                        }
                    }
                    // Replace the page
                    for(size_t j = 0; j < frames.size(); ++j){
                        if(frames[j] == pageToReplace){
                            frames[j] = page;
                            break;
                        }
                    }
                }
            }

            // Create a snapshot for history
            std::vector<int> currentFrames = frames;
            framesHistory[i] = currentFrames;
        }
        
        printTable(pageReferences, framesHistory, status, frameCount);
        std::cout << "Total Page Hits: " << pageHits << std::endl;
        std::cout << "Total Page Faults: " << pageFaults << std::endl;
    }
};

// ==============================================================================
// MemoryManager Class for Memory Allocation
// ==============================================================================
/**
 * @class MemoryManager
 * @brief Simulates First-Fit, Best-Fit, and Worst-Fit memory allocation.
 */
class MemoryManager {
private:
    void printAllocation(const std::vector<int>& processes, const std::vector<int>& originalBlocks, const std::vector<int>& allocation, const std::vector<int>& finalBlocks) {
        std::cout << std::left << std::setw(15) << "Process No."
                  << std::left << std::setw(15) << "Process Size"
                  << std::left << std::setw(15) << "Block No."
                  << std::left << std::setw(15) << "Original Hole Size"
                  << std::left << std::setw(15) << "Remaining Size"
                  << std::endl;
        std::cout << std::string(75, '-') << std::endl;
        
        for (size_t i = 0; i < processes.size(); ++i) {
            std::cout << std::left << std::setw(15) << i + 1
                      << std::left << std::setw(15) << processes[i];
            if (allocation[i] != -1) {
                std::cout << std::left << std::setw(15) << allocation[i] + 1
                          << std::left << std::setw(15) << originalBlocks[allocation[i]]
                          << std::left << std::setw(15) << finalBlocks[allocation[i]]
                          << std::endl;
            } else {
                std::cout << std::left << std::setw(15) << "Not Allocated"
                          << std::left << std::setw(15) << "-"
                          << std::left << std::setw(15) << "-"
                          << std::endl;
            }
        }
        std::cout << std::endl;
    }
public:
    void firstFit(std::vector<int> blocks, const std::vector<int>& processes) {
        std::cout << "\n--- First-Fit Memory Allocation ---" << std::endl;
        std::vector<int> originalBlocks = blocks;
        std::vector<int> allocation(processes.size(), -1);
        
        for (size_t i = 0; i < processes.size(); ++i) {
            for (size_t j = 0; j < blocks.size(); ++j) {
                if (blocks[j] >= processes[i]) {
                    allocation[i] = j;
                    blocks[j] -= processes[i];
                    break;
                }
            }
        }
        
        printAllocation(processes, originalBlocks, allocation, blocks);
    }
    
    void bestFit(std::vector<int> blocks, const std::vector<int>& processes) {
        std::cout << "\n--- Best-Fit Memory Allocation ---" << std::endl;
        std::vector<int> originalBlocks = blocks;
        std::vector<int> allocation(processes.size(), -1);
        
        for (size_t i = 0; i < processes.size(); ++i) {
            int bestIdx = -1;
            for (size_t j = 0; j < blocks.size(); ++j) {
                if (blocks[j] >= processes[i]) {
                    if (bestIdx == -1 || blocks[bestIdx] > blocks[j]) {
                        bestIdx = j;
                    }
                }
            }
            if (bestIdx != -1) {
                allocation[i] = bestIdx;
                blocks[bestIdx] -= processes[i];
            }
        }
        
        printAllocation(processes, originalBlocks, allocation, blocks);
    }

    void worstFit(std::vector<int> blocks, const std::vector<int>& processes) {
        std::cout << "\n--- Worst-Fit Memory Allocation ---" << std::endl;
        std::vector<int> originalBlocks = blocks;
        std::vector<int> allocation(processes.size(), -1);
        
        for (size_t i = 0; i < processes.size(); ++i) {
            int worstIdx = -1;
            for (size_t j = 0; j < blocks.size(); ++j) {
                if (blocks[j] >= processes[i]) {
                    if (worstIdx == -1 || blocks[worstIdx] < blocks[j]) {
                        worstIdx = j;
                    }
                }
            }
            if (worstIdx != -1) {
                allocation[i] = worstIdx;
                blocks[worstIdx] -= processes[i];
            }
        }
        
        printAllocation(processes, originalBlocks, allocation, blocks);
    }
};

// ==============================================================================
// Menu and Interactive Functions
// ==============================================================================
void runDeadlockInteractive() {
    clearScreen();
    DeadlockDetector detector;
    int numProcesses, numResources;

    std::cout << "\n--- Deadlock Detection ---" << std::endl;
    std::cout << "Enter the number of processes: ";
    std::cin >> numProcesses;
    std::cout << "Enter the number of resources: ";
    std::cin >> numResources;

    std::vector<std::vector<int>> allocation(numProcesses, std::vector<int>(numResources));
    std::vector<std::vector<int>> maxDemand(numProcesses, std::vector<int>(numResources));
    std::vector<int> available(numResources);

    // Get allocation from user
    std::cout << "\nEnter resource allocations for each process:" << std::endl;
    for (int i = 0; i < numProcesses; ++i) {
        std::cout << "P" << i << " is allocated to (enter resource counts separated by spaces): ";
        for (int j = 0; j < numResources; ++j) {
            std::cin >> allocation[i][j];
        }
    }

    // Get maximum demand from user
    std::cout << "\nEnter maximum resource demand for each process:" << std::endl;
    for (int i = 0; i < numProcesses; ++i) {
        std::cout << "P" << i << " is requesting (enter resource counts separated by spaces): ";
        for (int j = 0; j < numResources; ++j) {
            std::cin >> maxDemand[i][j];
        }
    }

    std::cout << "\nEnter Available Resources:" << std::endl;
    for (int i = 0; i < numResources; ++i) {
        std::cout << "R" << i << " available: ";
        std::cin >> available[i];
    }
    
    std::cout << "\nRunning Deadlock Detection Algorithm..." << std::endl;
    detector.detectDeadlock(allocation, maxDemand, available);
}

void runPagingInteractive() {
    clearScreen();
    PageManager pm;
    int choice = 0;
    std::string pageString;

    std::cout << "\n--- Paging Simulation ---" << std::endl;
    std::cout << "Enter the page reference sequence (e.g., 7 0 1 2 0): ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear the buffer
    std::getline(std::cin, pageString);

    std::vector<int> pageReferences;
    std::istringstream iss(pageString);
    int page;
    while (iss >> page) {
        pageReferences.push_back(page);
    }

    if (pageReferences.empty()) {
        std::cout << "No page references entered. Returning to main menu." << std::endl;
        return;
    }
    
    do {
        clearScreen();
        std::cout << "\nSelect a Page Replacement Algorithm:" << std::endl;
        std::cout << "1. FIFO (Frame Size: 3)" << std::endl;
        std::cout << "2. LRU (Frame Size: 4)" << std::endl;
        std::cout << "3. Optimal (Frame Size: 4)" << std::endl;
        std::cout << "4. Go Back" << std::endl;
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        switch(choice) {
            case 1:
                pm.simulateFIFO(pageReferences);
                break;
            case 2:
                pm.simulateLRU(pageReferences);
                break;
            case 3:
                pm.simulateOptimal(pageReferences);
                break;
            case 4:
                std::cout << "Returning to main menu..." << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
                break;
        }
        if (choice >= 1 && choice <= 3) {
            std::cout << "\nPress Enter to return to the paging menu..." << std::endl;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cin.get();
        }
    } while (choice != 4);
}

void runMemoryAllocationInteractive() {
    clearScreen();
    MemoryManager mm;
    int numBlocks, numProcesses;
    
    std::string blocksString, processesString;

    std::cout << "\n--- Memory Allocation Simulation ---" << std::endl;
    std::cout << "Enter the number of memory holes: ";
    std::cin >> numBlocks;
    std::vector<int> blocks(numBlocks);
    std::cout << "Enter the size of each hole (separated by spaces): ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, blocksString);
    std::istringstream issBlocks(blocksString);
    for (int i = 0; i < numBlocks; ++i) {
        if (!(issBlocks >> blocks[i])) {
            std::cout << "Invalid input. Please try again." << std::endl;
            return;
        }
    }

    std::cout << "Enter the number of processes: ";
    std::cin >> numProcesses;
    std::vector<int> processes(numProcesses);
    std::cout << "Enter the size of each process (separated by spaces): ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, processesString);
    std::istringstream issProcesses(processesString);
    for (int i = 0; i < numProcesses; ++i) {
        if (!(issProcesses >> processes[i])) {
            std::cout << "Invalid input. Please try again." << std::endl;
            return;
        }
    }
    
    int choice = 0;
    do {
        clearScreen();
        std::cout << "\nSelect a Memory Allocation Method:" << std::endl;
        std::cout << "1. First Fit" << std::endl;
        std::cout << "2. Best Fit" << std::endl;
        std::cout << "3. Worst Fit" << std::endl;
        std::cout << "4. Go Back" << std::endl;
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        switch(choice) {
            case 1:
                mm.firstFit(blocks, processes);
                break;
            case 2:
                mm.bestFit(blocks, processes);
                break;
            case 3:
                mm.worstFit(blocks, processes);
                break;
            case 4:
                std::cout << "Returning to main menu..." << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
                break;
        }
        if (choice >= 1 && choice <= 3) {
            std::cout << "\nPress Enter to return to the memory allocation menu..." << std::endl;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cin.get();
        }
    } while (choice != 4);
}

void showMenu() {
    int choice = 0;
    do {
        clearScreen();
        std::cout << "\n=======================================" << std::endl;
        std::cout << "          OS SIMULATOR MENU" << std::endl;
        std::cout << "=======================================" << std::endl;
        std::cout << "1. Deadlock Detection" << std::endl;
        std::cout << "2. Page Replacement Algorithm" << std::endl;
        std::cout << "3. Memory Allocation Method" << std::endl;
        std::cout << "4. Exit" << std::endl;
        std::cout << "Enter your choice: ";
        
        std::cin >> choice;

        switch (choice) {
            case 1:
                runDeadlockInteractive();
                break;
            case 2:
                runPagingInteractive();
                break;
            case 3:
                runMemoryAllocationInteractive();
                break;
            case 4:
                std::cout << "Exiting program. Goodbye!" << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
                break;
        }
        if (choice >= 1 && choice <= 3) {
            std::cout << "\nPress Enter to continue to the main menu..." << std::endl;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cin.get();
        }
    } while (choice != 4);
}

int main() {
    showMenu();
    return 0;
}
