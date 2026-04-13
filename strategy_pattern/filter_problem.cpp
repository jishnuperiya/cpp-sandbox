
    #include <vector>
    #include <memory>
    #include <iostream>

    // strategy interface

    class Filter
    {
        public:
        virtual bool apply(int) = 0;
        virtual ~Filter() = default;
    };

    //stragegy implementations

    class isEven : public Filter
    {
        public:
        bool apply(int x) override
        {
            return x % 2 ==0;
        }
    };

    class isGreaterThan : public Filter
    {
        private:
        int threshold;
        public:
        isGreaterThan(int x) : threshold(x) {}
        bool apply(int x) override
        {
            return x > threshold;
        }
    };

    // context class

    class filterExecutor
    {
        private:
        std::unique_ptr<Filter> filter_;
        public:
        filterExecutor(std::unique_ptr<Filter> filter)
            : filter_(std::move(filter)) {}
        
        std::vector<int> filter(const std::vector<int>& numbers)
        {
            std::vector<int> results;
            for(const auto& num : numbers)
            {
                if(filter_->apply(num))
                {
                results.push_back(num);
                }
            }
            return results;
        }

    };

    // main function

    int main()
    {
    auto filter = std::make_unique<isEven>();
    filterExecutor filter_stuff(std::move(filter));
    std::vector <int> nums = { 1 , 2 , 3 , 4 , 5, 6};
    auto filtered_vector = filter_stuff.filter(nums);
    for(const auto& num : filtered_vector) std::cout << num << std::endl;
    return 0;
    }