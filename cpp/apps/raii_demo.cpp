#include <iostream>
class Resource
{
public:
    Resource()
    {
        std::cout << "Resource acquired\n";
    }

    ~Resource()
    {
        std::cout << "Resource released\n";
    }

    void use() const
    {
        std::cout << "Resource is being used\n";
    }
};

void process()
{
    Resource resource;

    resource.use();

    std::cout << "Leaving process()\n";
}

int main()
{
    std::cout << "Program started\n";

    process();

    std::cout << "Program finished\n";

    return 0;
}