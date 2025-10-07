/**********************************************\
*
*  Crash report example for Linux.
*  by Andrey A. Ugolnik
*  https://github.com/reybits
*
* Usage:
* struct Crash
* {
*     int get() const
*     {
*         return m_member;
*     }
*
*     int m_member = 0;
* };
*
* void foo()
* {
*     signal(SIGSEGV, crash_report::catchCrash);
*
*     auto crash = reinterpret_cast<Crash*>(nullptr);
*     auto result = crash->get();
* }
*
\**********************************************/

#include <cstdio>
#include <cstdlib>
#include <execinfo.h>

namespace crash_report
{
    void reportTrouble()
    {
        void* callstack[128] = { 0 };
        int frames = backtrace(callstack, sizeof(callstack) / sizeof(callstack[0]));
        char** strs = backtrace_symbols(callstack, frames);

        // Here we output the backtrace to the file crash_report.txt.
        // You can also output other useful info - OS version, program version, etc.
        FILE* f = fopen("crash_report.txt", "w");
        if (f != nullptr)
        {
            for (int i = 0; i < frames; i++)
            {
                fprintf(f, "%s\n", strs[i]);
            }
            fclose(f);
        }
        free(strs);

        // Here we would send the crash_report.txt to our server.
        // system("curl -A \"MyAppCrashReporter\" --form report_file=@\"crash_report.txt\" http://reports.myserver.com");
    }

    void catchCrash(int signum)
    {
        reportTrouble();         // отправляем краш-репорт
        signal(signum, SIG_DFL); // перепосылаем сигнал
        exit(3);                 // выходим из программы
    }

} // namespace crash_report
