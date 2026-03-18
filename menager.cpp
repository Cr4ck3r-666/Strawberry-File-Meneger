#include <iostream>
#include <filesystem>
#include <unistd.h>
#include <fstream>
#include <string>

using namespace std;
namespace fs=filesystem;

void printPerm(fs::perms p) 
{
    cout<< ((p & fs::perms::owner_read)  != fs::perms::none ? 'r' : '-')
        << ((p & fs::perms::owner_write) != fs::perms::none ? 'w' : '-')
        << ((p & fs::perms::owner_exec)  != fs::perms::none ? 'x' : '-')
        << ((p & fs::perms::group_read)  != fs::perms::none ? 'r' : '-')
        << ((p & fs::perms::group_write) != fs::perms::none ? 'w' : '-')
        << ((p & fs::perms::group_exec)  != fs::perms::none ? 'x' : '-')
        << ((p & fs::perms::others_read) != fs::perms::none ? 'r' : '-')
        << ((p & fs::perms::others_write)!= fs::perms::none ? 'w' : '-')
        << ((p & fs::perms::others_exec) != fs::perms::none ? 'x' : '-')<<endl;
}

void pasek(int moment) 
{
    const int length = 50;
    int pos = (moment * length) / 100;
    cout<<"\r[";
    for (int i = 0; i < length; i++) 
    {
        if (i < pos) 
        {
            cout<<"=";
        } 
        else if (i == pos) 
        {
            cout<<">";
        } 
        else 
        {
            cout<<" ";
        }
    }
    cout<<"]"<<moment<<"%"<<endl;
}

void print_tree(const fs::path& path, int depth = 0) 
{
    for (int i = 0; i < depth; ++i) 
    {
        std::cout << "│   ";
    }

    std::cout << "├── " << path.filename().string() << "\n";

    if (fs::is_directory(path)) 
    {
        for (const auto& entry : fs::directory_iterator(path)) 
        {
            print_tree(entry.path(), depth + 1);
        }
    }
}

int main()
{
    string command;
    string color = "\033[31m";
    string actual_directory = fs::current_path().string();
    string current_directory;

    while(true)
    {
        cout<<color<<"$> ";
        cin>>command;

        if(command == "color_settings")
        {
            cout<<" Avilable color's:"<<endl;
            cout<<"========================"<<endl;
            cout<<" 1) Grey "<<endl;
            cout<<" 2) Red"<<endl;
            cout<<" 3) Green"<<endl;
            cout<<" 4) Yellow"<<endl;
            cout<<" 5) Dark blue"<<endl;
            cout<<" 6) Violet"<<endl;
            cout<<" 7) Blue"<<endl;
            cout<<"Change Your's favorite:"<<endl;
            int i;
            cin>>i;
            switch(i)
            {
                case 1:
                {
                    color = "\032[30m ";
                    break;
                }

                case 2:
                {
                    color = "\034[31m ";
                    break;
                }

                case 3:
                {
                    color = "\033[32m ";
                    break;
                }

                case 4:
                {
                    color = "\33[33m ";
                    break;
                }

                case 5:
                {
                    color = "\033[34m ";
                    break;
                }

                case 6:
                {
                    color = "\033[35m ";
                    break;
                }

                case 7:
                {
                    color = "\033[36m ";
                    break;
                }

            }
        }
        
        else if(command == "copy")
        {
            string copy_from;
            string copy_to;

            cout<<"Enter file or folder to copying:"<<endl;
            cin>>copy_from;
            cout<<"Enter dedicated directory:"<<endl;
            cin>>copy_to;   

            fs::copy(copy_from,copy_to);
            pasek(100);
        }

        else if(command == "del")
        {
            string sourcePath;

            cout << "Enter source file/folder path: ";
            cin>>sourcePath;
            fs::remove(sourcePath);
        }

        else if(command == "mkd")
        {
            string folder_name;
            cout<<"Enter folder name:"<<endl;
            cin>>folder_name;
            fs::create_directory(folder_name);
        }

        else if(command == "mkf")
        {
            string file_name;

            cout<<"Enter file name:"<<endl;
            cin>>file_name;
            fstream File;
            File.open(file_name,ios_base::app);
            if(File.is_open())
            {
                cout<<"File was created"<<endl;
            }
            else
            {
                cout<<"File error"<<endl;
            }
            File.close();
        }

        else if(command == "move")
        {
            string sourcePath;
            string destinationPath;

            cout << "Enter source file/folder path: ";
            cin>>sourcePath;

            cout << "Enter destination folder path: ";
            cin>>destinationPath;

            try 
            {
                fs::path src(sourcePath);
                fs::path dst = fs::path(destinationPath) / src.filename();

                try 
                {
                    fs::rename(src, dst);
                    cout << "Moved successfully\n";
                }
                catch (const fs::filesystem_error&) 
                {
                    cout << "Moved failed\n";

                    if (fs::is_directory(src)) 
                    {
                        fs::copy(src, dst, fs::copy_options::recursive);
                        fs::remove_all(src);
                    }
                    else 
                    {
                        fs::copy(src, dst);
                        fs::remove(src);
                    }

                    cout << "Moved successfully \n";
                }
            }
            catch (const exception& e) 
            {
                cerr << "Error: " << e.what() << "\n";
            }
        }

        else if(command == "where")
        {
            cout << "You are in: "<< actual_directory << '\n';
        }

        else if(command == "strawberry")
        {
            string line;
            ifstream file ("logo.txt");
            if (file.is_open())
            {
                while ( getline (file,line) )
                {
                cout << line << '\n';
                }
                file.close();
            }

            cout<<" "<<endl;
            cout<<"Avilable commands:"<<endl;
            cout<<"strawberry - printing (this) help message"<<endl;
            cout<<"copy - copy file or folder pleace to pleace"<<endl;
            cout<<"del - deleting file or folder"<<endl;
            cout<<"chdir - change directory up"<<endl;
            cout<<"mkd - making directory"<<endl;
            cout<<"mkf - making file"<<endl;
            cout<<"fsize - size of file"<<endl;
            cout<<"where - printing actual directory"<<endl;
            cout<<"move - moving file or folder pleace to pleace"<<endl;
            cout<<"permv - view permisions of file or folder"<<endl;
            cout<<"permadd - add permivions"<<endl;
            cout<<"permrm - removepermadd permivions"<<endl;
            cout<<"list - listing of all file's and folder's in current directory"<<endl;
            cout<<"tree - tree of filders and files"<<endl;
            cout<<"rename - rename file or folder"<<endl;
            cout<<"editor - run text editor"<<endl;
            cout<<"img - printing selected image"<<endl;
            cout<<"color_settings - change color theme"<<endl;
            cout<<"exit - exit of file meneger"<<endl;
        }

        else if(command == "img")
        {
            system("python3 img.py");
        }

        else if(command == "list")
        {
            fs::path path = actual_directory;
            try 
            {
                for (const auto& entry : fs::directory_iterator(path)) 
                {
                    cout << entry.path() << "\n";
                }
            } 
            catch (const fs::filesystem_error& e) 
            {
                cerr << "Error: " << e.what() << "\n";
            }
        }

        else if(command == "tree")
        {
            fs::path dir = current_directory; // starting directory
            std::cout << dir.string() << "\n";
            for (const auto& entry : fs::directory_iterator(dir)) 
            {
                print_tree(entry.path());
            }
        }

        else if(command == "chdir")
        {
            cout<<"Selct directory:"<<endl;
            cin>>current_directory;
            actual_directory = current_directory;
        }

        else if(command == "fsize")
        {
            string name;
            cout<<"Enter file name:"<<endl;
            cin>> name;
            fs::path p = name;
            uintmax_t size = fs::file_size(p);
            cout << "Size: " << size << " bytes\n";
        }

        else if(command == "permv")
        {
            string f_name;
            cout<<"Enter file or directory:"<<endl;
            cin>>f_name;

            fs::perms perm = fs::status(f_name).permissions();
            printPerm(perm);
        }

        else if(command == "permadd")
        {
            string name;

            cout<<"Enter file or folder name:"<<endl;
            cin>>name;
            cout<<"Enter permission to add:"<<endl;
            cout<<" "<<endl;
            cout<<" 1. owner read"<<endl;
            cout<<" 2. owner write"<<endl;
            cout<<" 3. owner execute"<<endl;
            cout<<" 4. group read"<<endl;
            cout<<" 5. group write"<<endl;
            cout<<" 6. group execute"<<endl;
            cout<<" 7. others read"<<endl;
            cout<<" 8. others write"<<endl;
            cout<<" 9. others execute"<<endl;
            cout<<" 10. owner all"<<endl;
            cout<<" 11. group all"<<endl;
            cout<<" 12. others all"<<endl;
            cout<<"============================="<<endl;
            int i;
            cin>>i;
            switch(i)
            {
                case 1:
                {
                    fs::permissions(name,fs::perms::owner_read,fs::perm_options::add);
                    break;
                }

                case 2:
                {
                    fs::permissions(name,fs::perms::owner_write,fs::perm_options::add);
                    break;
                }

                case 3:
                {
                    fs::permissions(name,fs::perms::owner_exec,fs::perm_options::add);
                    break;
                }
                case 4:
                {
                    fs::permissions(name,fs::perms::group_read,fs::perm_options::add);
                    break;
                }
                case 5:
                {
                    fs::permissions(name,fs::perms::group_write,fs::perm_options::add);
                    break;
                }
                case 6:
                {
                    fs::permissions(name,fs::perms::group_exec,fs::perm_options::add);
                }
                case 7:
                {
                    fs::permissions(name,fs::perms::others_read,fs::perm_options::add);
                    break;
                }
                case 8:
                {
                    fs::permissions(name,fs::perms::others_write,fs::perm_options::add);
                    break;
                }
                case 9:
                {
                    fs::permissions(name,fs::perms::others_exec,fs::perm_options::add);
                    break;
                }
                case 10:
                {
                    fs::permissions(name,fs::perms::owner_all,fs::perm_options::add);
                    break;
                }
                case 11:
                {
                    fs::permissions(name,fs::perms::group_all,fs::perm_options::add);
                    break;
                }
                case 12:
                {
                    fs::permissions(name,fs::perms::others_all,fs::perm_options::add);
                    break;
                }
                default:
                {
                    cout<<"Bad option"<<endl;
                    break;
                }
            }
        }

        else if(command == "permrm")
        {
            string name;

            cout<<"Enter file or folder name:"<<endl;
            cin>>name;
            cout<<"Enter permission to remove:"<<endl;
            cout<<" "<<endl;
            cout<<" 1. owner read"<<endl;
            cout<<" 2. owner write"<<endl;
            cout<<" 3. owner execute"<<endl;
            cout<<" 4. group read"<<endl;
            cout<<" 5. group write"<<endl;
            cout<<" 6. group execute"<<endl;
            cout<<" 7. others read"<<endl;
            cout<<" 8. others write"<<endl;
            cout<<" 9. others execute"<<endl;
            cout<<" 10. owner all"<<endl;
            cout<<" 11. group all"<<endl;
            cout<<" 12. others all"<<endl;
            cout<<"============================="<<endl;
            int i;
            cin>>i;
            switch(i)
            {
                case 1:
                {
                    fs::permissions(name,fs::perms::owner_read,fs::perm_options::remove);
                    break;
                }

                case 2:
                {
                    fs::permissions(name,fs::perms::owner_write,fs::perm_options::remove);
                    break;
                }

                case 3:
                {
                    fs::permissions(name,fs::perms::owner_exec,fs::perm_options::remove);
                    break;
                }
                case 4:
                {
                    fs::permissions(name,fs::perms::group_read,fs::perm_options::remove);
                    break;
                }
                case 5:
                {
                    fs::permissions(name,fs::perms::group_write,fs::perm_options::remove);
                    break;
                }
                case 6:
                {
                    fs::permissions(name,fs::perms::group_exec,fs::perm_options::remove);
                    break;
                }
                case 7:
                {
                    fs::permissions(name,fs::perms::others_read,fs::perm_options::remove);
                    break;
                }
                case 8:
                {
                    fs::permissions(name,fs::perms::others_write,fs::perm_options::remove);
                    break;
                }
                case 9:
                {
                    fs::permissions(name,fs::perms::others_exec,fs::perm_options::remove);
                    break;
                }
                case 10:
                {
                    fs::permissions(name,fs::perms::owner_all,fs::perm_options::remove);
                    break;
                }
                case 11:
                {
                    fs::permissions(name,fs::perms::group_all,fs::perm_options::remove);
                    break;
                }
                case 12:
                {
                    fs::permissions(name,fs::perms::others_all,fs::perm_options::remove);
                    break;
                }
    
                default:
                {
                    cout<<"Bad option"<<endl;
                    break;
                }
            }
        }

        else if(command == "rename")
        {
            string source;
            string name;

            cout<<"Enter source file or directory:"<<endl;
            cin>>source;
            cout<<"Enter new name:"<<endl;
            cin>>name;

            fs::rename(source,name);
        }

        else if(command == "editor")
        {
            cout<<" "<<endl;
            cout<<" Set up text editor:"<<endl;
            cout<<" 1. Nano"<<endl;
            cout<<" 2. Neo Vim"<<endl;
            cout<<" 3. Helix"<<endl;
            cout<<" 4. Exit"<<endl;
            cout<<"=================="<<endl;
            int i;
            cin>>i;
            switch (i)
            {
                case 1:
                {
                    if(fs::exists("/bin/nano"))
                    {
                        system("nano");
                    }
                    else
                    {
                        cout<<"This editor is not installed"<<endl;
                    }
                    break;
                }
                case 2:
                {
                    if(fs::exists("/bin/nvim"))
                    {
                        system("nvim");
                    }
                    else
                    {
                        cout<<"This editor is not installed"<<endl;
                    }
                    break;
                }

                case 3:
                {
                    system("flatpak run com.helix_editor.Helix");
                    break;
                }

                case 4:
                {
                    return 0;
                }

                default:
                {
                    cout<<"Bad option"<<endl;
                }
            }
        }
        
        else if(command == "exit")
        {
            return 0;
        }

        else
        {
            cout<<"Invalid command"<<endl;
        }        
    }
    return 0;
}