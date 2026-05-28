#include <afxwin.h>
#include <afxcmn.h>
#include <afxdlgs.h>

#include "TaskStore.h"

#define IDC_TASK_LIST 1001
#define IDC_TITLE_EDIT 1002
#define IDC_PRIORITY_COMBO 1003
#define IDC_COMPLETED_CHECK 1004
#define IDC_ADD_BUTTON 1005
#define IDC_UPDATE_BUTTON 1006
#define IDC_DELETE_BUTTON 1007
#define IDC_CLEAR_BUTTON 1008
#define IDC_SAVE_BUTTON 1009
#define IDC_LOAD_BUTTON 1010
#define IDC_TEST_BUTTON 1011
#define IDC_STATUS_LABEL 1012

namespace
{
    CString ToCString(const std::wstring& value)
    {
        return CString(value.c_str());
    }

    std::wstring FromCString(const CString& value)
    {
        return std::wstring(value.GetString());
    }
}

class CMainFrame : public CFrameWnd
{
public:
    CMainFrame()
    {
        Create(nullptr, L"MFC 任务管理器", WS_OVERLAPPEDWINDOW, CRect(100, 100, 820, 520));
    }

protected:
    afx_msg int OnCreate(LPCREATESTRUCT createStruct)
    {
        if (CFrameWnd::OnCreate(createStruct) == -1)
        {
            return -1;
        }

        CreateControls();
        SeedSampleTasks();
        RefreshTaskList();
        return 0;
    }

    afx_msg void OnTaskSelectionChanged()
    {
        const int selection = m_taskList.GetCurSel();
        if (selection == LB_ERR)
        {
            return;
        }

        const TaskItem& task = m_store.Items()[static_cast<size_t>(selection)];
        m_titleEdit.SetWindowTextW(ToCString(task.title));
        m_priorityCombo.SelectString(-1, ToCString(task.priority));
        m_completedCheck.SetCheck(task.completed ? BST_CHECKED : BST_UNCHECKED);
    }

    afx_msg void OnAddTask()
    {
        TaskItem task = ReadForm();
        if (task.title.empty())
        {
            AfxMessageBox(L"请输入任务标题。");
            return;
        }

        m_store.AddTask(task.title, task.priority, task.completed);
        RefreshTaskList();
        m_taskList.SetCurSel(static_cast<int>(m_store.Items().size() - 1));
        UpdateStatus();
    }

    afx_msg void OnUpdateTask()
    {
        const int selection = m_taskList.GetCurSel();
        if (selection == LB_ERR)
        {
            AfxMessageBox(L"请选择要更新的任务。");
            return;
        }

        TaskItem task = ReadForm();
        if (task.title.empty())
        {
            AfxMessageBox(L"请输入任务标题。");
            return;
        }

        m_store.UpdateTask(static_cast<size_t>(selection), task);
        RefreshTaskList();
        m_taskList.SetCurSel(selection);
        UpdateStatus();
    }

    afx_msg void OnDeleteTask()
    {
        const int selection = m_taskList.GetCurSel();
        if (selection == LB_ERR)
        {
            AfxMessageBox(L"请选择要删除的任务。");
            return;
        }

        m_store.DeleteTask(static_cast<size_t>(selection));
        RefreshTaskList();
        ClearForm();
    }

    afx_msg void OnClearTasks()
    {
        if (AfxMessageBox(L"确定要清空所有任务吗？", MB_YESNO | MB_ICONQUESTION) != IDYES)
        {
            return;
        }

        m_store.Clear();
        RefreshTaskList();
        ClearForm();
    }

    afx_msg void OnSaveTasks()
    {
        CFileDialog dialog(FALSE, L"txt", L"tasks.txt", OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, L"Text Files (*.txt)|*.txt||", this);
        if (dialog.DoModal() != IDOK)
        {
            return;
        }

        if (m_store.Save(FromCString(dialog.GetPathName())))
        {
            AfxMessageBox(L"任务已保存。");
        }
        else
        {
            AfxMessageBox(L"保存任务失败。");
        }
    }

    afx_msg void OnLoadTasks()
    {
        CFileDialog dialog(TRUE, L"txt", nullptr, OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, L"Text Files (*.txt)|*.txt||", this);
        if (dialog.DoModal() != IDOK)
        {
            return;
        }

        if (m_store.Load(FromCString(dialog.GetPathName())))
        {
            RefreshTaskList();
            ClearForm();
            AfxMessageBox(L"任务已加载。");
        }
        else
        {
            AfxMessageBox(L"加载任务失败。");
        }
    }

    afx_msg void OnTestButton()
    {
        AfxMessageBox(L"MFC 任务管理器按钮测试成功！");
    }

    DECLARE_MESSAGE_MAP()

private:
    void CreateControls()
    {
        m_taskList.Create(WS_CHILD | WS_VISIBLE | WS_BORDER | LBS_NOTIFY | WS_VSCROLL, CRect(20, 20, 360, 360), this, IDC_TASK_LIST);

        CreateLabel(L"任务标题", CRect(390, 25, 470, 48), m_titleLabel);
        m_titleEdit.Create(WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL, CRect(480, 20, 760, 48), this, IDC_TITLE_EDIT);

        CreateLabel(L"优先级", CRect(390, 75, 470, 98), m_priorityLabel);
        m_priorityCombo.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST, CRect(480, 70, 760, 160), this, IDC_PRIORITY_COMBO);
        m_priorityCombo.AddString(L"低");
        m_priorityCombo.AddString(L"中");
        m_priorityCombo.AddString(L"高");
        m_priorityCombo.SetCurSel(1);

        m_completedCheck.Create(L"已完成", WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX, CRect(480, 120, 620, 145), this, IDC_COMPLETED_CHECK);

        m_addButton.Create(L"添加", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, CRect(390, 180, 475, 215), this, IDC_ADD_BUTTON);
        m_updateButton.Create(L"更新", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, CRect(485, 180, 570, 215), this, IDC_UPDATE_BUTTON);
        m_deleteButton.Create(L"删除", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, CRect(580, 180, 665, 215), this, IDC_DELETE_BUTTON);
        m_clearButton.Create(L"清空", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, CRect(675, 180, 760, 215), this, IDC_CLEAR_BUTTON);

        m_saveButton.Create(L"保存", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, CRect(390, 235, 510, 270), this, IDC_SAVE_BUTTON);
        m_loadButton.Create(L"加载", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, CRect(525, 235, 645, 270), this, IDC_LOAD_BUTTON);
        m_testButton.Create(L"测试按钮", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, CRect(660, 235, 760, 270), this, IDC_TEST_BUTTON);

        m_statusLabel.Create(L"", WS_CHILD | WS_VISIBLE, CRect(20, 385, 760, 415), this, IDC_STATUS_LABEL);
    }

    void CreateLabel(const wchar_t* text, const CRect& rect, CStatic& label)
    {
        label.Create(text, WS_CHILD | WS_VISIBLE, rect, this);
    }

    void SeedSampleTasks()
    {
        m_store.AddTask(L"新建一个任务", L"中", false);
        m_store.AddTask(L"点击测试按钮", L"低", true);
    }

    TaskItem ReadForm() const
    {
        CString title;
        CString priority;
        m_titleEdit.GetWindowTextW(title);
        m_priorityCombo.GetWindowTextW(priority);

        return TaskItem{
            FromCString(title),
            FromCString(priority),
            m_completedCheck.GetCheck() == BST_CHECKED
        };
    }

    void ClearForm()
    {
        m_titleEdit.SetWindowTextW(L"");
        m_priorityCombo.SetCurSel(1);
        m_completedCheck.SetCheck(BST_UNCHECKED);
        UpdateStatus();
    }

    void RefreshTaskList()
    {
        m_taskList.ResetContent();
        const std::vector<TaskItem>& items = m_store.Items();

        for (const TaskItem& item : items)
        {
            CString row;
            row.Format(L"【%s】%s%s",
                item.priority.c_str(),
                item.completed ? L"（已完成）" : L"",
                item.title.c_str());
            m_taskList.AddString(row);
        }

        UpdateStatus();
    }

    void UpdateStatus()
    {
        CString status;
        status.Format(L"总数：%zu    已完成：%zu    未完成：%zu",
            m_store.Items().size(),
            m_store.CompletedCount(),
            m_store.Items().size() - m_store.CompletedCount());
        m_statusLabel.SetWindowTextW(status);
    }

    TaskStore m_store;

    CListBox m_taskList;
    CStatic m_titleLabel;
    CStatic m_priorityLabel;
    CEdit m_titleEdit;
    CComboBox m_priorityCombo;
    CButton m_completedCheck;
    CButton m_addButton;
    CButton m_updateButton;
    CButton m_deleteButton;
    CButton m_clearButton;
    CButton m_saveButton;
    CButton m_loadButton;
    CButton m_testButton;
    CStatic m_statusLabel;
};

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
    ON_WM_CREATE()
    ON_LBN_SELCHANGE(IDC_TASK_LIST, &CMainFrame::OnTaskSelectionChanged)
    ON_BN_CLICKED(IDC_ADD_BUTTON, &CMainFrame::OnAddTask)
    ON_BN_CLICKED(IDC_UPDATE_BUTTON, &CMainFrame::OnUpdateTask)
    ON_BN_CLICKED(IDC_DELETE_BUTTON, &CMainFrame::OnDeleteTask)
    ON_BN_CLICKED(IDC_CLEAR_BUTTON, &CMainFrame::OnClearTasks)
    ON_BN_CLICKED(IDC_SAVE_BUTTON, &CMainFrame::OnSaveTasks)
    ON_BN_CLICKED(IDC_LOAD_BUTTON, &CMainFrame::OnLoadTasks)
    ON_BN_CLICKED(IDC_TEST_BUTTON, &CMainFrame::OnTestButton)
END_MESSAGE_MAP()

class CMfcTaskManagerApp : public CWinApp
{
public:
    BOOL InitInstance() override
    {
        CWinApp::InitInstance();

        auto* mainFrame = new CMainFrame();
        m_pMainWnd = mainFrame;
        mainFrame->ShowWindow(SW_SHOW);
        mainFrame->UpdateWindow();

        return TRUE;
    }
};

CMfcTaskManagerApp theApp;
