#pragma once

#include <string>
#include <vector>

struct TaskItem
{
    std::wstring title;
    std::wstring priority;
    bool completed = false;
};

class TaskStore
{
public:
    int AddTask(const std::wstring& title, const std::wstring& priority, bool completed);
    bool UpdateTask(size_t index, const TaskItem& task);
    bool DeleteTask(size_t index);
    void Clear();

    const std::vector<TaskItem>& Items() const;
    size_t CompletedCount() const;

    bool Save(const std::wstring& path) const;
    bool Load(const std::wstring& path);

private:
    std::vector<TaskItem> m_items;
};
