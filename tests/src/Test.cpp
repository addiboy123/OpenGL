#include "Test.hpp"
#include "TestClearColor.hpp"
#include "imgui.h"

void test::Test::onUpdate(float deltaTime) {}
void test::Test::onRender() {}
void test::Test::onImGuiRender() {}



test::TestMenu::TestMenu(Test *&currentTestPointer) : m_CurrentTest(currentTestPointer){
}

void test::TestMenu::onImGuiRender(){
    for(auto& test : m_Tests){
        if(ImGui::Button(test.first.c_str())){
            m_CurrentTest= test.second();
        }
    }
}