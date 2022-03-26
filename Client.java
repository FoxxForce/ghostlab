import java.io.*;
import java.net.*;

public class Client{
    public static void main(String[] args){
        try{
            if(args.length<2){
                System.out.println("2 arguments attendu : Adresse Hote et Port");
                return;
            }
            Socket sock = new Socket(args[0], Integer.valueOf(args[1]));
            BufferedReader br = new BufferedReader(new InputStreamReader(sock.getInputStream()));
            String req = "";
            for(int i = 0; i<5; i++){
                req = req + (char)br.read();
            }
            if(req.equals("GAMES")){
                //do something
            }
        } catch(Exception e){
            e.printStackTrace();
        }
    }
}