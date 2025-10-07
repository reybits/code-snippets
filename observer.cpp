/**********************************************\
*
*  Simple Observer pattern implementation in C++
*  by Andrey A. Ugolnik
*  https://github.com/reybits
*
\**********************************************/

#include <iostream>
#include <list>
#include <string>

class ISupervised;

// Observer interface
class IObserver
{
public:
    virtual ~IObserver() = default;
    virtual void handleEvent(const ISupervised&) = 0;
};

// Supervised interface
class ISupervised
{
public:
    virtual ~ISupervised() = default;

    void add(IObserver* observer)
    {
        m_observers.push_back(observer);
    }

    void remove(IObserver* observer)
    {
        m_observers.remove(observer);
    }

protected:
    void notify()
    {
        for (auto observer : m_observers)
        {
            observer->handleEvent(*this);
        }
    }

private:
    std::list<IObserver*> m_observers;
};

// A supervised string class
class cSupervisedString : public ISupervised
{
public:
    const std::string& get() const
    {
        return m_str;
    }

    void set(const std::string& str)
    {
        m_str = str;
        notify();
    }

private:
    std::string m_str;
};

// Prints the observed string into cout
class cReflector : public IObserver
{
public:
    virtual void handleEvent(const ISupervised& observer)
    {
        auto& o = dynamic_cast<const cSupervisedString&>(observer);
        std::cout << o.get() << std::endl;
    }
};

// Prints the length of observed string into cout
class cCounter : public IObserver
{
public:
    virtual void handleEvent(const ISupervised& observer)
    {
        auto& o = dynamic_cast<const cSupervisedString&>(observer);
        std::cout << "length = " << o.get().length() << std::endl;
    }
};

int main()
{
    cSupervisedString str;
    cReflector refl;
    cCounter cnt;

    str.add(&refl);
    str.set("Hello, World!");
    std::cout << std::endl;

    str.remove(&refl);
    str.add(&cnt);
    str.set("World, Hello!");
    std::cout << std::endl;

    return 0;
}
