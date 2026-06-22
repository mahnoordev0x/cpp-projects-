#include <iostream>
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include <windows.h>
using namespace std;
class Node
{
public:
    int x,y;
    Node* next;
public:
    Node(int b, int c)
    {
        x=b;
        y=c;
        next=nullptr;
    }
};
class Snake
{
private:
    Node* head;
    int foodx, foody;
    int height, width;
    int dx, dy;
    int newx, newy;
public:
    Snake(int d, int e)
    {
        Node* newnode=new Node(d,e);
        head=newnode;
        height=10;
        width=15;
        dx=0;
        dy=1;
        food_generation();
    }
    void changedirection(int key)
    {
        if(key=='a'&& dy!=-1)
        {
            dx=0;
            dy=-1;
        }
        else if(key=='d' && dy!=-1)
        {
            dx=0;
            dy=1;
        }
        else if(key=='w' && dx!=1)
        {
            dx=-1;
            dy=0;
        }
        else if(key=='s' && dx!=-1)
        {
            dx=1;
            dy=0;
        }
    }
    void movement()
    {

        newx=head->x + dx;
        newy=head->y + dy;
        Node* newnode=new Node(newx, newy);
        newnode->next=head;
        head=newnode;
    }
    void food_generation()
    {
        do{
            foodx=rand()% height;
            foody=rand()% width;
        }while(onSnake(foodx, foody));
    }
    bool onSnake(int x, int y)
    {
        Node* temp=head;
        while(temp!=nullptr)
        {
            if(temp->x==x && temp->y==y)
                return true;
            temp=temp->next;
        }
        return false;
    }
    void growth()
    {
        if(head->x==foodx && head->y==foody)
        {
            food_generation();
        }
        else
        {
            //remove tail
            Node* temp=head;
            while(temp->next->next!=nullptr)
            {
                temp=temp->next;
            }
            delete temp->next;
            temp->next=nullptr;
        }
    }
    bool collision()
    {
        //with wall
        if(head->x<0 || head->x>=height || head->y<0 || head->y>=width)
            return true;
        //self collision
        Node* temp=head->next;
        while(temp!=nullptr)
        {
            if(head->x==temp->x && head->y==temp->y)
                return true;
            temp=temp->next;
        }
        return false;
    }
       void display()
    {
        system("cls");
        for (int j = 0; j < width + 2; j++) cout << "#";
        cout << endl;

        for (int i = 0; i < height; i++)
        {
            cout << "#";
            for (int j = 0; j < width; j++)
            {
                if (i == head->x && j == head->y)
                    cout << "O";
                else if (i == foodx && j == foody)
                    cout << "F";
                else if (onSnake(i, j))
                    cout << "*";
                else
                    cout << " ";
            }
            cout << "#" << endl;
        }

        for (int j = 0; j < width + 2; j++) cout << "#";
        cout << endl;
    }

};
int main()
{
    srand(time(0));
    Snake snake(5,5);
    char key='d';
    while(true)
    {
        if(_kbhit())
        {
        char temp=_getch();
        snake.changedirection(temp);
        }
        snake.movement();
        snake.growth();
        snake.display();
        if(snake.collision())
        {
            cout<<" Game Over!"<<endl;
            break;
        }
        Sleep(400);
    }
    return 0;
}
