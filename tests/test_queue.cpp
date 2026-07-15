#include <atomic>
#include <thread>
#include <vector>

#include "ThreadSafeQueue.h"
#include "test_framework.h"

int main() {
    app::ThreadSafeQueue<int> queue;
    std::atomic<long long> sum{0};
    std::atomic<int> consumed{0};

    const int producers = 4;
    const int perProducer = 1000;

    std::thread consumer([&]() {
        int value = 0;
        while (queue.waitAndPop(value)) {
            sum += value;
            ++consumed;
        }
    });

    std::vector<std::thread> workers;
    for (int p = 0; p < producers; ++p) {
        workers.emplace_back([&queue]() {
            for (int i = 0; i < perProducer; ++i) {
                queue.push(1);
            }
        });
    }
    for (std::thread& worker : workers) {
        worker.join();
    }

    while (consumed.load() < producers * perProducer) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

    queue.stop();
    consumer.join();

    CHECK_EQ(sum.load(), static_cast<long long>(producers * perProducer));
    CHECK_EQ(consumed.load(), producers * perProducer);

    app::ThreadSafeQueue<int> emptyQueue;
    emptyQueue.stop();
    int out = 0;
    CHECK(!emptyQueue.waitAndPop(out));

    REPORT_RESULTS();
}
