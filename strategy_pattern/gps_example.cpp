#include <iostream>

#include <memory>
/*
strategy pattern has 3 main components:
1. strategy interface
2. strategy implementations
3. context class
*/

// Strategy Interface
class TravelStrategy
{
public:
    virtual void planRoute() = 0;
    virtual ~TravelStrategy() = default;
};

// strategy implemenations
class Car : public TravelStrategy
{
    public:
    Car() = default;
    void planRoute() override
    {
        std::cout << "driving with car" << std::endl;
    }
    ~Car()
    {
        std::cout << "car destructor called" << std::endl;
    }
};

class Walk : public TravelStrategy
{
    public:
    Walk() = default;
    void planRoute() override
    {
        std::cout << "lets go by walking" << std::endl;
    }
    ~Walk()
    {
        std::cout << "walk destructor called" << std::endl;
    }
};

//contex class
class GPSPlanner
{
    private:
    std::unique_ptr<TravelStrategy> travel_means;
    
    public:
    GPSPlanner()
      : travel_means(nullptr){}
    GPSPlanner(std::unique_ptr<TravelStrategy> strategy) 
      : travel_means(std::move(strategy))
    {
    }

    void calcRoute()
    {
        travel_means -> planRoute();
    }

    ~GPSPlanner() = default;
        
};

int main() 
{
    std::unique_ptr<TravelStrategy> strategy = std::make_unique<Walk>();
    GPSPlanner routeplanner(std::move(strategy));
    routeplanner.calcRoute();
    return 0;
}