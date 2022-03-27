import java.io.*;
import java.net.*;
import java.util.Scanner;

public class Request{
    private BufferedReader br;
    private PrintWriter pw;
    public Request(BufferedReader br, PrintWriter pw){
        this.br = br;
        this.pw = pw;
    }
    
    public void readServRequest(){
        try{
            char[] buf = new char[5];
            br.read(buf,0,5);
            String req = new String(buf);
            if(req.equals("GAMES")){
                String end = "";
                String nbGames = "";
                while(!end.equals("***")){
                    char val = (char)br.read();
                    if(val == '*'){
                        end += val;
                    }else if(val != ' '){
                        nbGames += val;
                    }
                }
                System.out.println("Il y a actuellement "+nbGames+" parties disponibles.");
            }
        } catch(Exception e){
            e.printStackTrace();
        }
    }

    public void sendServRequest(){
        try{
            BufferedReader sys = new BufferedReader(new InputStreamReader(System.in));
            char[] buf = new char[5];
            sys.read(buf,0,5);
            String req = new String(buf);
            if(req.equals("NEWPL")){
                Scanner in = new Scanner(System.in);
                System.out.println("Enter id (must be 8 characters) :");
                String id = in.nextLine();
                System.out.println("Enter port number (4 integers) :");
                int port = in.nextInt();
                pw.print("NEWPL "+id+" "+port+"***");
                pw.flush();
            }
        } catch(Exception e){
            e.printStackTrace();
        }
    }

}