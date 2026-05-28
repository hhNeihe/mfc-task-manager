#include "TaskStore.h"

#include <fstream>

namespace
{
    std::wstring EscapeField(const std::wstring& value)
    {
        std::wstring escaped;
        for (wchar_t ch : value)
        {
            if (ch == L'\\' || ch == L'\t' || ch == L'\n' || ch == L'\r')
            {
                escaped.push_back(L'\\');
            }

            switch (ch)
            {
            case L'\t':
                escaped.push_back(L't');
                break;
            case L'\n':
                escaped.push_back(L'n');
                break;
            case L'\r':
                escaped.push_back(L'r');
                break;
            default:
                escaped.push_back(ch);
                break;
            }
        }
        return escaped;
    }

    std::wstring UnescapeField(const std::wstring& value)
    {
        std::wstring unescaped;
        bool escaped = false;

        for (wchar_t ch : value)
        {
            if (escaped)
            {
                switch (ch)
                {
                case L't':
                    unescaped.push_back(L'\t');
                    break;
                case L'n':
                    unescaped.push_back(L'\n');
                    break;
                case L'r':
                    unescaped.push_back(L'\r');
                    break;
                default:
                    unescaped.push_back(ch);
                    break;
                }
                escaped = false;
            }
            else if (ch == L'\\')
            {
                escaped = true;
            }
            else
            {
                unescaped.push_back(ch);
            }
        }

        if (escaped)
        {
            unescaped.push_back(L'\\');
        }

        return unescaped;
    }
}

int TaskStore::AddTask(const std::wstring& title, const std::wstring& priority, bool completed)
{
    m_items.push_back(TaskItem{ title, priority, completed });
    return static_cast<int>(m_items.size() - 1);
}

bool TaskStore::UpdateTask(size_t index, const TaskItem& task)
{
    if (index >= m_items.size())
    {
        return false;
    }

    m_items[index] = task;
    return true;
}

bool TaskStore::DeleteTask(size_t index)
{
    if (index >= m_items.size())
    {
        return false;
    }

    m_items.erase(m_items.begin() + static_cast<std::ptrdiff_t>(index));
    return true;
}

void TaskStore::Clear()
{
    m_items.clear();
}

const std::vector<TaskItem>& TaskStore::Items() const
{
    return m_items;
}

size_t TaskStore::CompletedCount() const
{
    size_t count = 0;
    for (const TaskItem& item : m_items)
    {
        if (item.completed)
        {
            ++count;
        }
    }
    return count;
}

bool TaskStore::Save(const std::wstring& path) const
{
    std::wofstream file(path);
    if (!file)
    {
        return false;
    }

    for (const TaskItem& item : m_items)
    {
        file << EscapeField(item.title) << L'\t'
             << EscapeField(item.priority) << L'\t'
             << (item.completed ? L"1" : L"0") << L'\n';
    }

    return true;
}

bool TaskStore::Load(const std::wstring& path)
{
    std::wifstream file(path);
    if (!file)
    {
        return false;
    }

    std::vector<TaskItem> loaded;
    std::wstring line;

    while (std::getline(file, line))
    {
        const size_t firstTab = line.find(L'\t');
        const size_t secondTab = firstTab == std::wstring::npos ? std::wstring::npos : line.find(L'\t', firstTab + 1);

        if (firstTab == std::wstring::npos || secondTab == std::wstring::npos)
        {
            continue;
        }

        TaskItem item;
        item.title = UnescapeField(line.substr(0, firstTab));
        item.priority = UnescapeField(line.substr(firstTab + 1, secondTab - firstTab - 1));
        item.completed = line.substr(secondTab + 1) == L"1";
        loaded.push_back(item);
    }

    m_items = loaded;
    return true;
}
