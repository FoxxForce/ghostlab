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
                buf = new char[5];
                br.read(buf,0,5);
                byte nbGames = (byte) buf[1];
                System.out.println("Il y a actuellement "+nbGames+" parties disponibles.");
                buf = new char[12*nbGames];
                br.read(buf,0,12*nbGames);
                System.out.println(String.valueOf(buf));
                for(int i=0; i<nbGames; i++){
                    System.out.println("Partie " + (byte) buf[6+12*i] + " : Nombre de joueurs " + (byte) buf[8+12*i]);
                }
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
                System.out.println("Entrez une identifiant (8 caractères exactement) :");
                String id = in.nextLine();
                System.out.println("Entrez un port (4 chiffres) :");
                int port = in.nextInt();
                pw.print("NEWPL "+id+" "+port+"***");
                pw.flush();
            }else if(req.equals("GAME?")){
                pw.print("GAME?***");
                pw.flush();
            }else if(req.equals("LIST?")){
                Scanner in = new Scanner(System.in);
                System.out.println("Entrez le numéro de la partie :");
                int m = in.nextInt();
                pw.print("LIST? "+m+"***");
                pw.flush();
            }else if(req.equals("UNREG")){
                pw.print("UNREG***");
                pw.flush();
            }else if(req.equals("SIZE?")){
                Scanner in = new Scanner(System.in);
                System.out.println("Entrez le numéro de la partie :");
                int m = in.nextInt();
                pw.print("SIZE? "+m+"***");
                pw.flush();
            }else{
                System.out.println("Commande non reconnue");
            }
        } catch(Exception e){
            e.printStackTrace();
        }
    }

}