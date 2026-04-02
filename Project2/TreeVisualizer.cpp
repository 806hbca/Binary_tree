#include "TreeVisualizer.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThread]
int main(array<String^>^ args) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    TreeVisualization::TreeForm form;
    Application::Run(% form);

    return 0;
}