#include <iostream>
struct Node
{
	void (*handler)(const std::string&);
	Node* next;
	Node(void (*handl)(const std::string&)) :handler(handl), next(nullptr)
	{
	};
};
struct EventSystem {
	Node* head;
	Node* tail;
	EventSystem() :head(nullptr), tail(nullptr) {};
	void registerHandler(void(*handler)(const std::string&))
	{
		Node* node = new Node(handler);
		if (head == nullptr)
		{
			head = tail = node;
		}
		else {
			tail->next = node;
			tail = node;
		}
	};
	void triggerEvent(const std::string& message)
	{
		Node* current = head;
		while (current != nullptr)
		{
			current->handler(message);
			current = current->next;
		}
	};
};

void onUserLogin(const std::string& msg)
{
	std::cout << "Пользователь вошел в систему: " << msg << std::endl;
};
void onUserLogout(const std::string& msg)
{
	std::cout << "Пользователь вышел из системы: " << msg << std::endl;
}
void onError(const std::string& msg)
{
	std::cout << "Произошла ошибка!" << std::endl;
}
int main()
{
	setlocale(0, "Russian");
	EventSystem sys;
	sys.registerHandler(onUserLogin);
	sys.registerHandler(onUserLogout);
	sys.registerHandler(onError);
	sys.triggerEvent("Косолапый админ");
	return 0;
}