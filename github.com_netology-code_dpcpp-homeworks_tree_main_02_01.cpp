#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

class IText {
public:
    virtual ~IText() = default;
    virtual void render(const string& data) = 0;
};

class Text : public IText {
public:
    void render(const string& data) override {
        cout << data;
    }
};

class TextDecorator : public IText {
protected:
    IText* wrappee;

public:
    TextDecorator(IText* w) : wrappee(w) {}
    virtual ~TextDecorator() { delete wrappee; }
    void render(const string& data) override {
        wrappee->render(data);
    }
};

class Paragraph : public TextDecorator {
public:
    Paragraph(IText* w) : TextDecorator(w) {}

    void render(const string& data) override {
        cout << "<p>";
        wrappee->render(data);
        cout << "</p>";
    }
};

class Reversed : public TextDecorator {
public:
    Reversed(IText* w) : TextDecorator(w) {}

    void render(const string& data) override {
        string reversed = data;
        reverse(reversed.begin(), reversed.end());
        wrappee->render(reversed);
    }
};

class Link : public TextDecorator {
public:
    Link(IText* w) : TextDecorator(w) {}

    void render(const string& href, const string& text) {
        cout << "<a href=" << href << ">";
        wrappee->render(text);
        cout << "</a>";
    }

    void render(const string& data) override {
        wrappee->render(data);
    }
};

int main() {
    cout << "Paragraph:\n";
    IText* p = new Paragraph(new Text());
    p->render("Hello world");
    cout << "\n\n";

    cout << "Reversed:\n";
    IText* r = new Reversed(new Text());
    r->render("Hello world");
    cout << "\n\n";

    cout << "Link:\n";
    Link* l = new Link(new Text());
    l->render("netology.ru", "Hello world");
    cout << "\n\n";

    return 0;
}
