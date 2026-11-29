#include <GLFW/glfw3.h>
#include "window.hpp"

RATH::Window::Window(u32 w, u32 h, const char* windowName) :
	WIDTH(w), HEIGHT(h), TITLE(windowName)
{
	initWindow();
}

RATH::Window::~Window() {
	glfwDestroyWindow(window);
	glfwTerminate();
}

void RATH::Window::waitEvents() {
	glfwWaitEvents();
	return;
}

RATH::FramebufferSize RATH::Window::getFramebufferSize() const {
	int w = 0, h = 0;
	glfwGetFramebufferSize(window, &w, &h);

	return { static_cast<u32>(w), static_cast<u32>(h) };
}

void RATH::Window::initWindow() {
	glfwInit();
	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	
	window = glfwCreateWindow(WIDTH, HEIGHT, TITLE, nullptr, nullptr);

	if (!window) {
		throw std::runtime_error("ERROR: window.cpp -> initWindow()");
	}

	glfwSetWindowUserPointer(window, this);
	glfwSetFramebufferSizeCallback(window, framebufferResizeCallback);
}

bool RATH::Window::shouldClose() {
	return glfwWindowShouldClose(window);
}

void RATH::Window::pollEvents() {
	glfwPollEvents();
}

void RATH::Window::setFramebufferResized(bool info) {
	framebufferResized = info;
}

void RATH::Window::framebufferResizeCallback(GLFWwindow* window, int width, int height) {
	auto app = reinterpret_cast<Window*>(glfwGetWindowUserPointer(window));
	app->framebufferResized = true;
}
