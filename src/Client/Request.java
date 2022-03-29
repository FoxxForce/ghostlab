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
                for(int i=0; i<nbGames; i++){
                    System.out.println("Partie " + (byte) buf[6+12*i] + " : Nombre de joueurs " + (byte) buf[8+12*i]);
                }
            }
            else if(req.equals("LIST!")){
                buf = new char[7];
                br.read(buf,0,7);
                byte numGame = (byte) buf[1];
                byte nbPlayers = (byte) buf[3];
                System.out.println("Il y a actuellement "+nbPlayers+" joueurs dans la partie " + numGame + ".");
                buf = new char[17*nbPlayers];
                br.read(buf,0,17*nbPlayers);
                StringBuffer message = new StringBuffer();
                message.append(buf, 0, 17*nbPlayers);
                for(int i=0; i<nbPlayers; i++){
                    System.out.println(message.substring(6+17*i,14+17*i));
                }
            }
        } catch(Exception e){
            e.printStackTrace();
        }
    }

    public void sendServRequest(OutputStream os){
        try{
            BufferedReader sys = new BufferedReader(new InputStreamReader(System.in));
            char[] buf = new char[5];
            sys.read(buf,0,5);
            String req = new String(buf);
            if(req.equals("NEWPL")){
                Scanner in = new Scanner(System.in);
                System.out.println("Entrez un identifiant (8 caractères exactement) :");
                String id = in.nextLine();
                System.out.println("Entrez un port (4 chiffres) :");
                String port = in.nextLine();
                pw.print("NEWPL "+id+" "+port+"***");
                pw.flush();
            }else if(req.equals("GAME?")){
                pw.print("GAME?***");
                pw.flush();
            }else if(req.equals("LIST?")){
                Scanner in = new Scanner(System.in);
                System.out.println("Entrez le numéro de la partie :");
                int val = in.nextInt();
                byte m = (byte)val;
                byte[] mess = "LIST? m***".getBytes();
                mess[6] = m;
                os.write(mess);
                os.flush();
            }else if(req.equals("UNREG")){
                pw.print("UNREG***");
                pw.flush();
            }else if(req.equals("SIZE?")){
                Scanner in = new Scanner(System.in);
                System.out.println("Entrez le numéro de la partie :");
                int val = in.nextInt();
                byte m = (byte)val;
                byte[] mess = "SIZE? m***".getBytes();
                mess[6] = m;
                os.write(mess);
                os.flush();
            }else{
                System.out.println("Commande non reconnue");
            }
        } catch(Exception e){
            e.printStackTrace();
        }
    }

}
