#include<iostream>
#include<fstream>
using namespace std;
int maxsongs=5;
struct node
{
    string song;
    node* next;
    node* last;
};
struct histNode
{
    string song;
    histNode* next;
};
struct queueNode
{
    string song;
    queueNode* next;
};

class doublylist
{
    node* front;
    node* rear;
    node* current;
    histNode* historyTop;
    
    queueNode* qFront;
    queueNode* qRear;
    int scount;
    

public:
    doublylist()
    {
        front = rear = current = NULL;
        historyTop = NULL;
        qFront = qRear = NULL;
        
        scount=0;
    }

    void addSong(string name)
    {	 
		if (scount >= maxsongs)
	    {
	        cout << "Song limit reached. cannot add more songs.\n";
	        return;
	    }
        node* ptr = new node;
        ptr->song = name;

        if (rear == NULL)
        {
            front = rear = ptr;
            ptr->next = ptr->last = ptr;
            current = front;
        }
        else
        {
            ptr->next = front;
            ptr->last = rear;
            front->last = ptr;
            rear->next = ptr;
            rear = ptr;
        }
		scount++;
        cout << "Song added: " << name << endl;
        saveplaylisttofile();
        cout<< "Song added to file";

    }
    void saveplaylisttofile()
    {
    	ofstream file("songs.txt");
    	node *temp=front;
    	do
    	{
    		file<<temp->song<<endl;
    		temp=temp->next;
		}while(temp!=front);
    	
	}
    void display()
    {   int i=0;
        if (!front)
        {
            cout << "Playlist is empty\n";
            return;
        }

        node* temp = front;
        do
        {
            cout <<++i<<" : "<< temp->song << endl;
            temp = temp->next;
        } while (temp != front);
    }

    void pushHistory(string name)
    {
        histNode* h = new histNode;
        h->song = name;
        h->next = historyTop;
        historyTop = h;
    }

     void playFirstSong()
{
    if (!front)
    {
        cout << "Playlist is empty\n";
        return;
    }
    current = front; 
    cout << "Playing first song: " << current->song << endl;
    pushHistory(current->song);
}

void playNext()
{
    if (!current)
    {
        cout << "Playlist empty\n";
        return;
    }

    current = current->next;
    cout << "Playing next: " << current->song << endl;
    pushHistory(current->song);
}

void playPrevious()
{
    if (!current)
    {
        cout << "Playlist empty\n";
        return;
    }

    current = current->last; 
    cout << "Playing previous: " << current->song << endl;
    pushHistory(current->song);
   }



void showHistory()
    {
    	int i=0;
        if (!historyTop)
        {
            cout << "No songs played yet\n";
            return;
        }
		
        cout << "History of played songs:\n";
        histNode* temp = historyTop;
        while (temp)
        {
            cout <<++i<<" : "<<temp->song << endl;
            temp = temp->next;
        }
    }
    void savehistorytofile()
    {
    	ofstream file("history.txt");
    	histNode* temp = historyTop;
        while (temp)
        {
            file<<temp->song << endl;
            temp = temp->next;
        }
    	
	}

    
    void searchSong()
    {
        if (!front)
        {
            cout << "Playlist is empty\n";
            return;
        }

        string name;
        cout << "Enter song name to search: ";
        cin.ignore();
        getline(cin, name);

        node* temp = front;
        bool found = false;
        do
        {
            if (temp->song == name)
            {
                found = true;
                break;
            }
            temp = temp->next;
        } while (temp != front);

        if (found)
        {
            cout << "Song found in playlist.\n";
            char playChoice;
            cout << "Do you want to play it now? (y/n): ";
            cin >> playChoice;
            if (playChoice == 'y' || playChoice == 'Y')
            {
                cout << "Playing: " << temp->song << endl;
                pushHistory(temp->song);
            }
        }
        else
            cout << "Song not found.\n";
    }

    void addToQueue()
    {
        if (!front)
        {
            cout << "Playlist is empty\n";
            return;
        }

        string name;
        cout << "Enter song name to add to queue: ";
        cin.ignore();
        getline(cin, name);
        node* temp = front;
        bool found = false;
        do
        {
            if (temp->song == name)
            {
                found = true;
                break;
            }
            temp = temp->next;
        } while (temp != front);

        if (!found)
        {
            cout << "Song not found in playlist. Cannot add to queue.\n";
            return;
        }
       queueNode* q = new queueNode;
        q->song = name;
        q->next = NULL;

        if (!qFront)
        {
            qFront = qRear = q;
        }
        else
        {
            qRear->next = q;
            qRear = q;
        }

        cout << "Song added to queue: " << name << endl;
        savequeuetofile();
        cout<< "Song added to file";
    }
    void savequeuetofile(){
    	ofstream file("queue.txt");
    	queueNode* temp = qFront;
    	do
    	{
    		file<<temp->song<<endl;
    		temp=temp->next;
		}while(temp!=qFront);
    	
    	
	}

  
    void playFromQueue()
    {
        if (!qFront)
        {
            cout << "Queue is empty\n";
            return;
        }

        cout << "Playing from queue: " << qFront->song << endl;
        pushHistory(qFront->song);

        
        queueNode* temp = qFront;
        qFront = qFront->next;
        delete temp;
        if (!qFront)
		 qRear = NULL; 
    }

 
};

int main()
{
	system("color 0B"); 
    doublylist playlist;
    int choice;
    string name;
    string email, password;
    
    const string correctEmail = "itsme@gmail.com";
    const string correctPassword = "1234";

    cout << "\n\t\t\t\t\t     --- Welcome to Music Player ---\n";

   
    while (true)
    {
        cout << "Sign In to access your playlist\n";
        cout << "Enter your email:(hint:itsme@gmail.com)";
        cin >> email;
        cout << "Enter your password:(hint:1234) ";
        cin >> password;

        if (email == correctEmail && password == correctPassword)
        {
            cout << "\n\t\t\t\t\t  --- Sign In successful! Welcome!! ---\n";
            break;
        }
        else
        {
            cout << "Incorrect email or password. Please try again.\n\n";
        }
    }


    do
    {
        cout << "\n\n--- Music Player Menu ---\n\n";
        cout << "1. Add Song\n";
        cout << "2. Display Playlist\n";
        cout << "3. Play Song\n";
        cout << "4. Play Next\n";
        cout << "5. Play Previous\n";
        cout << "6. Search Song\n";
        cout << "7. Add to Queue\n";
        cout << "8. Play from Queue\n";
        cout << "9. Show History \n";
        cout << "10. Exit\n";
        cout << "11. Save History to file \n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter song name: ";
            cin.ignore();
            getline(cin, name);
            playlist.addSong(name);
            break;
        case 2:
            cout << "\nPlaylist:\n";
            playlist.display();
            break;
        case 3:
        	 playlist.playFirstSong();
            break;
       case 4:
             playlist.playNext();
            break;
        case 5:
            playlist.playPrevious();
            break;
        case 6:
            playlist.searchSong();
            break;
        case 7:
            playlist.addToQueue();
            break;
        case 8:
            playlist.playFromQueue();
            break;
        case 9:
            playlist.showHistory();
            break;
        case 10:
            cout << "Exiting...\n";
            break;
        case 11:
        	playlist.savehistorytofile();
        	break;
        default:
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 10);

    return 0;
}


