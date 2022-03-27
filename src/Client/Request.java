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
            String req = "";
            for(int i = 0; i<5; i++){
                req = req + (char)br.read();
            }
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
            String req = "";
            for(int i = 0; i<5; i++){
                req = req + (char)sys.read();
            }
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