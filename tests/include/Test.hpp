#pragma once
#include <vector>
#include <string>
#include <functional>
#include <iostream>

using namespace std;
namespace test{
    class Test{
        public:
            Test() = default;
            virtual ~Test() = default; // Always have destructors of base class defined as virtual

            virtual void onUpdate(float deltaTime);
            virtual void onRender();
            virtual void onImGuiRender();
    };

    class TestMenu : public Test{
        private:
            Test*& m_CurrentTest;
            vector<pair<const string,function<Test*()>>> m_Tests;

        public:
            TestMenu(Test*& currentTestPointer);
            void onImGuiRender() override;
            
            template<typename T>
            void RegisterTest(const string& TestName);
    };

    template <typename T>
    inline void TestMenu::RegisterTest(const string &TestName){
        cout<< "Registering Test: "<< TestName << endl;
        m_Tests.push_back({TestName,[](){return new T();}});
    }



}
