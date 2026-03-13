#include<iostream>
#include<vector>
#include<fstream>
using namespace std;
// kaam h iska sab k liye abstraction k liye ready and rendering ka
class DocumentRender{
    public:
    virtual string render()=0;
};
// inheriting an text ko render krne k liye responsible h
class TextElement : public DocumentRender{
    private:
    string text;
    public:
    TextElement(string &text){
        this->text=text;
    }
    string render() override{
        return text;
    }
};
class ImageElement : public DocumentRender{
    private:
    string ImagePath;
    public:
    ImageElement(string& imagePath){
        this->ImagePath = imagePath;
    }
    string render() override{
        return ImagePath;
    }
};
class Document{
    private:
    vector<DocumentRender*>documentElement;
    public:
    void add(DocumentRender* element){
        documentElement.push_back(element);
    }
    string render(){
        string res;
        for(auto i: documentElement){
            res+= i->render();
        }
        return res;
    }
};
class persistence{
    public:
    virtual void save(string data)=0;
};
class fileStorage : public persistence{
public:
    void save(string data) override {
        ofstream outFile("document.txt");
        if(outFile){
            outFile<< data;
            outFile.close();
            cout<<"Document saved to document.txt"<<endl;
        }
        else{
            cout<<"error!!!!";
        }
    }
};
class DocumentEditor{
private:
    Document* document;
    persistence* storage;
    string renderdoc;
    public:
    DocumentEditor(Document* document, persistence* storage){
        this->storage=storage;
        this->document = document;
    }
    void addText(string text){
        document->add(new TextElement(text));
    }
    void addimage(string image){
        document->add(new ImageElement(image));
    }
    string renderElement(){
        if(renderdoc.empty()){
            renderdoc=document->render();
        }
        return renderdoc;
    }
    void saveDoc(){
        storage->save(renderElement());
    }
};
int main(){
    Document* document = new Document();
    persistence* persistence = new fileStorage();
    DocumentEditor* editor = new DocumentEditor(document,persistence);
    editor->addText("heloidssuiguyieyy");
    editor->addimage("sgfukctuytucyt.jpg");
    cout<<editor->renderElement();
    editor->saveDoc();
    return 0;
}