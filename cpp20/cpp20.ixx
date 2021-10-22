module;

//#include <iostream>

export module cpp20;

export namespace cpp20 {

    int do_runners(void);
    void hello();

    // A class that's being exported
    class Consumer
    {
    public:
        void consume();
    };

}
