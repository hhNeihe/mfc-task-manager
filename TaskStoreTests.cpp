#include "TaskStore.h"

#include <cstdio>
#include <iostream>

namespace
{
    int g_failures = 0;

    void Check(bool condition, const char* message)
    {
        if (!condition)
        {
            std::cerr << "FAIL: " << message << '\n';
            ++g_failures;
        }
    }

    void TestAddUpdateDeleteAndStats()
    {
        TaskStore store;

        const int firstIndex = store.AddTask(L"Write outline", L"High", false);
        const int secondIndex = store.AddTask(L"Review draft", L"Low", true);

        Check(firstIndex == 0, "first task index is 0");
        Check(secondIndex == 1, "second task index is 1");
        Check(store.Items().size() == 2, "two tasks added");
        Check(store.CompletedCount() == 1, "completed count starts at 1");

        TaskItem updated{ L"Review final draft", L"Medium", false };
        Check(store.UpdateTask(1, updated), "update existing task succeeds");
        Check(store.Items()[1].title == L"Review final draft", "updated title stored");
        Check(store.CompletedCount() == 0, "completed count updates after edit");

        Check(!store.UpdateTask(9, updated), "update invalid index fails");
        Check(store.DeleteTask(0), "delete existing task succeeds");
        Check(store.Items().size() == 1, "one task remains after delete");
        Check(!store.DeleteTask(5), "delete invalid index fails");
    }

    void TestSaveAndLoad()
    {
        const std::wstring path = L"D:\\123\\MfcTaskManager\\task_store_test_data.txt";

        TaskStore store;
        store.AddTask(L"Alpha", L"High", false);
        store.AddTask(L"Beta", L"Low", true);
        Check(store.Save(path), "save succeeds");

        TaskStore loaded;
        Check(loaded.Load(path), "load succeeds");
        Check(loaded.Items().size() == 2, "loaded task count matches");
        Check(loaded.Items()[0].title == L"Alpha", "first loaded title matches");
        Check(loaded.Items()[1].priority == L"Low", "second loaded priority matches");
        Check(loaded.CompletedCount() == 1, "loaded completed count matches");

        _wremove(path.c_str());
    }
}

int main()
{
    TestAddUpdateDeleteAndStats();
    TestSaveAndLoad();

    if (g_failures > 0)
    {
        std::cerr << g_failures << " test(s) failed.\n";
        return 1;
    }

    std::cout << "All TaskStore tests passed.\n";
    return 0;
}
