#include "Application.h"
#include "Log.h"

int main()
{
    Log::init();
    Application application;
    while (application.isRunning()) {
        application.onUpdate();
    }
    return 0;
}